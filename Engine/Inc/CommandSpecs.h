/*-----------------------------------------------------------------------------
	FCommandSpec.
-----------------------------------------------------------------------------*/

struct FCommandSpec
{
	virtual ANSICHAR Type() const { return 0; }
	virtual void Serialize(FArchive& Ar) {}
	virtual void Execute(AActor* Actor) {}
};

template<class T> void ExecuteAnimCommand(AActor* Actor, FArchive& Ar, FLOAT CommandTimeSeconds)
{
	T Spec;

	Spec.Serialize(Ar);

	if( CommandTimeSeconds > Actor->AnimState->AnimTimeSeconds )
	{
		Actor->AnimState->Step(CommandTimeSeconds - Actor->AnimState->AnimTimeSeconds);
		Actor->AnimState->AnimTimeSeconds = CommandTimeSeconds;
	}

	Actor->Level->TimeSeconds = CommandTimeSeconds;

	Spec.Execute(Actor);
}

template<class T> void SetAnimFunc(DWI::AnimCommand* Command, T* Spec, FLOAT TimeSeconds)
{
	if( Command )
	{
		if( Command->CommandSpec.ArrayNum < sizeof(T) )
		{
			Command->CommandSpec.Free();
			Command->CommandSpec = DWI::array<unsigned char>(sizeof(T));
		}

		DWI::array<unsigned char> SpecArr((BYTE*)Spec, sizeof(T));
		Command->CommandSpec.Copy(SpecArr);

		Command->TimeSeconds = TimeSeconds;
	}
}

// AnimChannel spec
struct FAnimSpec : FCommandSpec
{
	DWI::AnimChannelSpec Spec;
	INT AnimSeqIndex;

	virtual ANSICHAR Type() const
	{
		return 'A';
	}
	virtual void Serialize(FArchive& Ar)
	{
		Ar << AR_INDEX(AnimSeqIndex);

		INT Flags = 0;

		if( Ar.IsLoading() )
		{
			Ar << AR_INDEX(Flags);

			Spec.bLoop = (Flags & 1) != 0;
			Spec.bModulate = (Flags & 2) != 0;
			Spec.bStack = (Flags & 4) != 0;
			Spec.move = (Flags >> 3) & 3;
		}
		else
		{
			if( Spec.bLoop )
				Flags |= 1;
			if( Spec.bModulate )
				Flags |= 2;
			if( Spec.bStack )
				Flags |= 4;

			Flags |= 8 * (Spec.move & 3);

			if( Spec.JointIndex != 0 )
				Flags |= 32;
			if( Spec.Amplitude != 1.0 )
				Flags |= 64;
			if( Spec.Rate != 1.0 )
				Flags |= 128;
			if( Spec.AnimTimescale != 0.0 )
				Flags |= 256;
			if( Spec.TweenTime >= 0.0 )
				Flags |= 512;
			if( Spec.ChannelElapsedTime >= 0.0 )
				Flags |= 1024;

			Ar << AR_INDEX(Flags);
		}

		if( (Flags & 32) != 0 )
			Ar << Spec.JointIndex;
		if( (Flags & 64) != 0 )
			Ar << Spec.Amplitude;
		if( (Flags & 128) != 0 )
			Ar << Spec.Rate;
		if( (Flags & 256) != 0 )
			Ar << Spec.AnimTimescale;
		if( (Flags & 512) != 0 )
			Ar << Spec.TweenTime;
		if( (Flags & 1024) != 0 )
			Ar << Spec.ChannelElapsedTime;
	}
	virtual void Execute(AActor* Actor)
	{
		if( !Actor->GetAnimState() )
			return;

		const FMeshAnimSeq* Seq = Actor->Mesh->GetAnimSeq(AnimSeqIndex);
		if( Seq )
		{
			Actor->AnimSequence = Seq->Name;
			Spec.AnimSeq = Seq->GetInfo();
			Spec.AnimName = *Seq->Name;
			if( Spec.Rate < 0.0 )
			{
				Spec.move = MOVE_Velocity;
				Spec.Rate *= -1.0;
			}
			Spec.LeftBallJointIndex = Actor->JointIndex(TEXT("L_Ball"), NULL);

#if ADDITIONS_FIXES
			// fix animations always looping in multiplayer
			DWI::AnimChannel* AnimChannel = DWI::AnimChannel::Find(*Actor->AnimState, Spec.AnimSeq);
			if( !AnimChannel || ( Actor->Role == ROLE_Authority || Actor->bClientAnim ) )
				AnimChannel = DWI::AnimChannel::Add(*Actor->AnimState, Spec);
#else
			DWI::AnimChannel* AnimChannel = DWI::AnimChannel::Add(*Actor->AnimState, Spec);
#endif

			SetAnimFunc<FAnimSpec>(AnimChannel, this, Actor->Level->TimeSeconds);
		}
		else
			Spec.AnimSeq = 0;
	}
};

// Dynamics (execAddDynamic, recoil when shot, invoke, etc.) spec
struct FDynamicSpec : FCommandSpec
{
	INT JointIndex; // for DWI::AnimCloth::FindCommand, JointSkel index
	FVector Loc;
	FVector Impulse;
	FLOAT Duration;

	virtual ANSICHAR Type() const
	{
		return 'D';
	}
	virtual void Serialize(FArchive& Ar)
	{
		INT IntDuration = Duration * 60.0;

		Ar << AR_INDEX(JointIndex);
		Ar << Loc;
		Ar << Impulse;

		Ar << AR_INDEX(IntDuration);

		if( Ar.IsLoading() )
			Duration = IntDuration / 60.0;
	}
	virtual void Execute(AActor* Actor)
	{
		DWI::AnimCloth* Cloth = DWI::AnimCloth::FindCommand(*Actor->AnimState, JointIndex);
		if( Cloth )
		{
			Cloth->Stop(Duration, true);
			Cloth->ApplyImpulse(JointIndex, Loc, Impulse);
			return;
		}

		Actor->UpdateSkelPlacement();

		DWI::SkelNode* JointSkel = Actor->AnimState->JointSkel;
		INT ParentIndex = JointIndex;
		while( JointSkel->Elements[ParentIndex]->NodeDepth > 2 )
			ParentIndex = JointSkel->ParentIndex(ParentIndex);

		Cloth = DWI::AnimCloth::AddRope(*Actor->AnimState, JointIndex, ParentIndex);
		if( Cloth )
		{
			DWI::AnimClothParams AnimClothParams;

			AnimClothParams.Params.StiffnessStretch = 50.0;
			AnimClothParams.Params.StiffnessFlex = 1.0;
			AnimClothParams.Params.Damping = 1.0;
			AnimClothParams.Params.Drag = 0.0;

			AnimClothParams.NewAnimParams.GravityScale = 0.0;
			AnimClothParams.NewAnimParams.CollideWorld = false;
			AnimClothParams.NewAnimParams.CollideMesh = false;
			AnimClothParams.NewAnimParams.unkBool = true;

			Cloth->SetParams(AnimClothParams);

			Cloth->Stop(Duration, false);
		}

		SetAnimFunc<FDynamicSpec>(Cloth, this, Actor->Level->TimeSeconds);
	}
};

// Modifier (execApplyMod, unused) spec
struct FModSpec : FCommandSpec
{
	INT JointIndex;
	UClass* ModifierClass;

	FModSpec()
	{
		ModifierClass = UModifier::StaticClass();
	}

	virtual ANSICHAR Type() const
	{
		return 'M';
	}
	virtual void Serialize(FArchive& Ar)
	{
		Ar << AR_INDEX(JointIndex);
		Ar << ModifierClass;

		Ar.Preload(ModifierClass);
	}
	virtual void Execute(AActor* Actor)
	{
		Actor->ApplyMod(Actor->JointName(JointIndex), ModifierClass);
	}
};

// SkelTarget spec
template<class T>
struct FTargetSpec : FCommandSpec
{
	T Target;
	INT JointLocIndex;
	bool bPersistent;
	bool bIgnoreConstraint;

	virtual ANSICHAR Type() const { return 0; }
	virtual void Serialize(FArchive& Ar) {} // can't be templated since Target serializes differently
	virtual void Execute(AActor* Actor)
	{
		DWI::Placement3 Place = DWI::Placement3::Identity;
		INT JointIndex = Actor->JointIndex((EName)JointLocIndex, &Place);

		if( JointIndex >= 0 )
		{
			DWI::BodyTarget BodyTarget(Target);

			DWI::SkelTargetSpec Spec;
			Spec.SetJoint(JointLocIndex);
			Spec.SetJointLoc(Place.Pos);
			Spec.SetTarget(BodyTarget);
			Spec.SetPersistent(bPersistent);
			Spec.bIgnoreConstraints = bIgnoreConstraint;

			DWI::SkelTarget* SkelTarget = DWI::SkelTarget::Add(*Actor->AnimState, Spec);
			SetAnimFunc<FTargetSpec<T>>(SkelTarget, this, Actor->Level->TimeSeconds);
		}
	}
};

// SkelTarget position spec
ANSICHAR FTargetSpec<FVector>::Type() const
{
	return 'P';
}
void FTargetSpec<FVector>::Serialize(FArchive& Ar)
{
	if( !Ar.IsLoading() )
	{
		JointLocIndex <<= 2;
		if( bPersistent )
			JointLocIndex |= 1;
		if( bIgnoreConstraint )
			JointLocIndex |= 2;
	}

	Ar << AR_INDEX(JointLocIndex);
	Ar << Target;

	if( Ar.IsLoading() )
	{
		bPersistent = (JointLocIndex & 1) != 0;
		bIgnoreConstraint = (JointLocIndex & 2) != 0;
	}

	JointLocIndex >>= 2;
}

// SkelTarget rotation spec
ANSICHAR FTargetSpec<DWI::Rotate3>::Type() const
{
	return 'R';
}
void FTargetSpec<DWI::Rotate3>::Serialize(FArchive& Ar)
{
	if( !Ar.IsLoading() )
	{
		JointLocIndex <<= 2;
		if( bPersistent )
			JointLocIndex |= 1;
		if( bIgnoreConstraint )
			JointLocIndex |= 2;
	}

	Ar << AR_INDEX(JointLocIndex);

	char CompRotX = 0, CompRotY = 0, CompRotZ = 0;
	if( !Ar.IsLoading() )
	{
		DWI::Vector3 RotVec = Target.Vector();
		if( Target.W < 0.0 )
			RotVec *= -1.0;

		CompRotX = RotVec.X * 127.0;
		CompRotY = RotVec.Y * 127.0;
		CompRotZ = RotVec.Z * 127.0;
	}
		
	Ar << CompRotX << CompRotY << CompRotZ;

	if( Ar.IsLoading() )
	{
		Target = DWI::VRotate3(CompRotX / 127.0, CompRotY / 127.0, CompRotZ / 127.0);
	}

	if( Ar.IsLoading() )
	{
		bPersistent = (JointLocIndex & 1) != 0;
		bIgnoreConstraint = (JointLocIndex & 2) != 0;
	}

	JointLocIndex >>= 2;
}

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
