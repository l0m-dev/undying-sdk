/*=============================================================================
	AActor.h.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.
=============================================================================*/

	// Constructors.
	AActor()
	{
		BaseJoint = 0;
		AnimState = NULL;
		CurrentMRMActorData = 0;
		MRMActorData[0] = NULL;
		MRMActorData[1] = NULL;
		BoundRenderRadius = 0.0;
		BoundRenderDistance = 0.0;
		if( bTimedTick )
			TimeSinceTick = appRandRange(0.0, MinTickTime);
	}
	void Destroy();

	// UObject interface.
	virtual INT* GetOptimizedRepList( BYTE* InDefault, FPropertyRetirement* Retire, INT* Ptr, UPackageMap* Map );
	virtual UBOOL ShouldDoScriptReplication() {return 1;}
	virtual UBOOL NoVariablesToReplicate(AActor *OldVer) {return 0;};
	virtual UBOOL CheckRecentChanges() {return 0;};
	virtual FLOAT UpdateFrequency(AActor *Viewer, FVector &ViewDir, FVector &ViewPos);
	void ProcessEvent( UFunction* Function, void* Parms, void* Result=NULL );
	void ProcessState( FLOAT DeltaSeconds );
	UBOOL ProcessRemoteFunction( UFunction* Function, void* Parms, FFrame* Stack );
	void ProcessDemoRecFunction( UFunction* Function, void* Parms, FFrame* Stack );
	void Serialize( FArchive& Ar );
	void InitExecution();
	void PostEditChange();
	void PostLoad();

	// AActor interface.
	class ULevel* GetLevel() const;
	class APlayerPawn* GetPlayerPawn() const;
	UBOOL IsPlayer() const;
	UBOOL IsOwnedBy( const AActor *TestOwner ) const;
	FLOAT WorldSoundRadius() const {return SoundRadius * SoundRadius;}
	FLOAT WorldVolumetricRadius() const {return VolumeRadius * VolumeRadius;}
	UBOOL IsBlockedBy( const AActor* Other ) const;
	UBOOL IsInZone( const AZoneInfo* Other ) const;
	UBOOL IsBasedOn( const AActor *Other ) const;
	FLOAT WorldLightRadius() const { return LightRadius * LightRadius; }
	virtual FLOAT GetNetPriority( AActor* Sent, FLOAT Time, FLOAT Lag );
	virtual UBOOL Tick( FLOAT DeltaTime, enum ELevelTick TickType );
	virtual void PostEditMove() {}
	virtual void PreRaytrace() {}
	virtual void PostRaytrace() {}
	virtual void Spawned() {}
	virtual void PreNetReceive();
	virtual void PostNetReceive();
	virtual void SetRenderBound(float) {} // unused, sets BoundRenderRadius and BoundRenderDistance
	virtual FCoords ToLocal() const
	{
		return GMath.UnitCoords / Rotation / Location;
	}
	virtual FCoords ToWorld() const
	{
		return GMath.UnitCoords * Location * Rotation;
	}
	FLOAT LifeFraction()
	{
		return Clamp( 1.f - LifeSpan / GetClass()->GetDefaultActor()->LifeSpan, 0.f, 1.f );
	}
	FVector GetCylinderExtent() const {return FVector(CollisionRadius,CollisionRadius,CollisionHeight);}
	AActor* GetTopOwner();
	UBOOL IsPendingKill() {return bDeleteMe;}

	// AActor collision functions.
	UPrimitive* GetPrimitive() const;
	UBOOL IsOverlapping( const AActor *Other ) const;

	// AActor general functions.
	void BeginTouch(AActor *Other);
	void EndTouch(AActor *Other, UBOOL NoNotifySelf);
	void SetOwner( AActor *Owner );
	UBOOL IsBrush()       const;
	UBOOL IsStaticBrush() const;
	UBOOL IsMovingBrush() const;
	bool PlayAnim(FName Sequence, const DWI::AnimChannelSpec& Spec);
	UBOOL IsAnimating() const;
	void SetCollision( UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers);
	void SetCollisionSize( FLOAT NewRadius, FLOAT NewHeight );
	void SetBase(AActor *NewBase, int bNotifyActor=1);
	void SetBase(AActor *NewBase, int BaseJointLocIndex, int SelfJointLocIndex, int bNotifyActor=1);
	FRotator GetViewRotation();
	FBox GetVisibilityBox();

	virtual void AdjustScale();

	// AActor audio.
	void MakeSound( USound *Sound, FLOAT Radius=0.f, FLOAT Volume=1.f, FLOAT Pitch=1.f );
	void CheckHearSound(APawn* Hearer, INT Flags, USound* Sound, FVector Parameters, FLOAT RadiusSquared);

	// Physics functions.
	void setPhysics(BYTE NewPhysics, AActor *NewFloor = NULL);
	void FindBase();
	virtual void performPhysics(FLOAT DeltaSeconds);
	void physProjectile(FLOAT deltaTime, INT Iterations);
	void processHitWall(FVector HitNormal, AActor *HitActor);
	void processLanded(FVector HitNormal, AActor *HitActor, FLOAT remainingTime, INT Iterations);
	void physFalling(FLOAT deltaTime, INT Iterations);
	void physRolling(FLOAT deltaTime, INT Iterations);
	void physicsRotation(FLOAT deltaTime);
	SWORD fixedTurn(SWORD current, SWORD desired, INT deltaRate, INT yawThreshold);
	inline void TwoWallAdjust(FVector &DesiredDir, FVector &Delta, FVector &HitNormal, FVector &OldHitNormal, FLOAT HitTime)
	{
		guard(AActor::TwoWallAdjust);

		if ((OldHitNormal | HitNormal) <= 0) //90 or less corner, so use cross product for dir
		{
			FVector NewDir = (HitNormal ^ OldHitNormal);
			NewDir = NewDir.SafeNormal();
			Delta = (Delta | NewDir) * (1.f - HitTime) * NewDir;
			if ((DesiredDir | Delta) < 0)
				Delta = -1 * Delta;
		}
		else //adjust to new wall
		{
			Delta = (Delta - HitNormal * (Delta | HitNormal)) * (1.f - HitTime); 
			if ((Delta | DesiredDir) <= 0)
				Delta = FVector(0,0,0);
		}
		unguard;
	}
	void physPathing(FLOAT DeltaTime);
	void physMovingBrush(FLOAT DeltaTime);
	void physTrailer(FLOAT DeltaTime);
	int moveSmooth(FVector Delta);

	// AI functions.
	void CheckNoiseHearing(FLOAT Loudness, FLOAT Radius);
	int TestCanSeeMe(APlayerPawn *Viewer);

	// Special editor behavior
	AActor* GetHitActor();

	AActor* GetProp(int);
	DWI::Placement3 AnimMoveRate();
	UMRMActorData* GetMRMActorData();
	bool bDoMRM(void)const;
	FName JointName(int JointIndex) const;
	DWI::Placement3 JointPlace(FName, bool);
	UAnimState* GetAnimState() const;
	FLOAT GetNotifyTime(FName SequenceName, FName NotifyFunction, FLOAT StartTime);
	float GetScale(void)const;

	// inline lighting functions called on lights, AtLocation is the point to be lit
	void LightContributionAndDirection(const FVector& AtLocation, FVector& OutDirection, FLOAT& OutContribution)
	{
		FVector Dir = AtLocation - Location;
		FLOAT Radius = LightRadius * (LightRadiusInner * LightRadius) / 256.0;

		FVector SpotlightDir = Dir;

		if( LightSource == LD_Plane )
		{
			FRotator ViewRot = GetViewRotation();
			OutContribution = (Dir | ViewRot.Vector()) * LightBrightness;
			OutDirection = ViewRot.Vector();
		}
		else
		{
			OutDirection = Dir;
			OutDirection.FastNormalize();

			SpotlightDir = Dir - OutDirection * Radius;
			OutContribution = SpotlightDir.DivSizeApprox() * LightBrightness;
		}

		if( LightSource == LD_Ambient )
			OutDirection = FVector(0, 0, 0);

		if( LightEffect == LE_Spotlight )
		{
			FRotator ViewRot = GetViewRotation();
			OutContribution = (Dir | ViewRot.Vector()) * LightBrightness;

			FLOAT InvCone = 1.0 - LightCone / 256.0;
			FLOAT SpotlightStrength = SpotlightDir.SizeSquared();

			FLOAT Dot = ViewRot.Vector() | SpotlightDir;

			if( Dot <= 0.0 || InvCone * InvCone * SpotlightStrength >= Dot * Dot )
			{
				OutContribution = 0.0;
			}
			else
			{
				FLOAT ConeFactor = 1.0 / (1.0 - InvCone);
				OutContribution = GMath.DivSqrtApprox(SpotlightStrength) * Dot * ConeFactor - ConeFactor * InvCone;
			}
		}
	}

	FVector LightDirection(const FVector& AtLocation)
	{
		FVector OutDirection;
		FLOAT OutContribution;
		LightContributionAndDirection(AtLocation, OutDirection, OutContribution);
		return OutDirection;
	}

	FLOAT LightContribution(const FVector& AtLocation)
	{
		FVector OutDirection;
		FLOAT OutContribution;
		LightContributionAndDirection(AtLocation, OutDirection, OutContribution);
		return OutContribution;
	}

	int IsCommonBase(class AActor const *, class AActor const *)const;
	int JointIndex(FName Name, DWI::Placement3* Place) const;
	int JointLocIndex(FName Name) const;
	int NumJoints(void)const;
	INT PlaySound(USound* Sound, INT Slot, bool bPropagate, FLOAT Volume, bool bNoOverride, FLOAT Radius, FLOAT Pitch, INT Flags);
	virtual bool IsDecal(void)const { return false; }
	virtual class UParticleList* GetParticleList();
	void AddDynamic(FName JointName, const FVector& Loc, const FVector& Impulse, FLOAT Duration);
	void AddTarget(FName BodyLoc, const DWI::Rotate3& Rot, bool bPersistent, bool bIgnoreConstraints);
	void AddTarget(FName BodyLoc, const FVector& Pos, bool bPersistent, bool bIgnoreConstraints);
	void ClearTarget(FName BodyLoc);
	void ClearTargets();
	void ApplyAnim(bool bMoveActor);
	void ApplyMod(FName JointName, UClass* ModClass);
	void ApplyMods();
	void ClearAnimations();
	void Debug(void)const;
	void DestroyLimb(FName BodyLoc);
	AActor* DetachLimb(FName BodyLoc, UClass* SpawnClass);
	void PlayImpactSound(INT Slot, UTexture* HitTexture, BYTE ImpactType, FVector Location, FLOAT Volume, FLOAT Radius, FLOAT Pitch);
	void SerializeAnimState(FArchive& Ar, INT MaxSize);
	void NetSerializeAnimState(FArchive& Ar, INT MaxSize);
	void SetActorData(INT Index);
	void SetDefaults(void);
	void StepAnim(FLOAT DeltaTime);
	void UpdateSkelPlacement();
	bool GetAnimPlacement(DWI::Placement3* Place);
	void physAttached(FLOAT deltaTime);

	// Natives.
	DECLARE_FUNCTION(execPollSleep)
	DECLARE_FUNCTION(execPollFinishAnim)
	DECLARE_FUNCTION(execPollFinishInterpolation)
	DECLARE_FUNCTION(execPollFinishSound)

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
