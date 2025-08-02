namespace DWI
{	
	class DWI_API SkelProp
	{
	public:
		int ID; // gets set to FName JointName
		bool MoveNode;
		float MaxVel;
		Cylinder CylinderBound;
		float BoundingRadius;
		float CumulativeRadius;
		VRotate3 RotLimits[2];

		SkelProp()
		{
			ID = 0;
			MoveNode = false;
			MaxVel = 0.0;
			BoundingRadius = 0.0;
			CumulativeRadius = 0.0;
		}

		void operator>>(Archive& Ar);
	};

	class DWI_API SkelNode
	{
	public:
		bool Visible;
		bool Tangible;
		const_ptr<SkelProp> Prop;
		SkelNode* Parent;
		short NodeIndex;
		short NodeDepth;
		array<SkelNode*> Elements;
		Placement3 RelPlace;
		
		SkelNode(SkelNode* NewParent, const Placement3& Place)
		{
			RelPlace = Place;
			Tangible = true;
			Visible = true;
			SetNewParent(NewParent);
		}

		SkelNode(SkelNode* NewParent, const SkelNode& Node)
		{
			Tangible = Node.Tangible;
			Visible = Node.Visible;
			Prop = Node.Prop;
			RelPlace = Node.RelPlace;
			SetNewParent(NewParent);
		}

		static void* operator new(size_t Size)
		{
			return GSystem->Malloc((unsigned int)Size);
		}

		static void operator delete(void* Ptr)
		{
			GSystem->Free(Ptr);
		}

		~SkelNode()
		{
			Detach(false);
			for( int i = 1; i < Elements.ArrayNum; i++ )
			{
				SkelNode* Node = Elements[i];
				Node->Parent = 0;
				Node->Elements.Data = 0;
				Node->Elements.ArrayNum = 0;
				delete Node;
			}
			if( !Parent )
				Elements.Free();
		}

		SkelNode* JointSkel();
		SkelNode& SetProp(const_ptr<SkelProp> NewProp);
		SkelNode* Elem(int Index);
		const SkelNode* Elem(int Index) const;
		SkelNode* pRoot() const;
		int ParentIndex(int Index) const;
		SkelNode* Find(int ID);
		int NumChildren() const;

		void Attach(SkelNode* Other);
		void Detach(bool bNewRoot);
		SkelNode* Clone(SkelNode* NewParent) const;

		void EnableAll(bool bVisible, bool bTangible);
		void SetState(const SkelNode* Other);
		void SetState(array<Placement3> Placements);

		Vector3 PositionAbs(const SkelNode* Other) const;
		Rotate3 RotationAbs(const SkelNode* Other) const;
		Placement3 PlacementAbs(const SkelNode* Other) const;

		void operator>>(Archive& Ar);

	private:
		void SetNewParent(SkelNode* NewParent);
		void CloneChildrenTo(SkelNode* ClonedNode) const;
		void UpdateRootTable();
	};
}
