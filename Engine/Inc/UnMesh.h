/*=============================================================================
	UnMesh.h: Unreal mesh objects.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.

	Revision history:
		* Created by Tim Sweeney
=============================================================================*/

#if SUPPORTS_PRAGMA_PACK
#pragma pack(push,OBJECT_ALIGNMENT)
#endif

enum EMeshFlags
{
	MF_MRM = 0x10000000, // Mesh is a multi resolution mesh.
};

// wrapper for DWI::Archive
class UnArchive : public DWI::Archive
{
public:
	FArchive& Ar;

	UnArchive(FArchive& Ar) : Ar(Ar)
	{
		bReading = Ar.IsLoading();
	}

	void Serialize(void* V, int Length)
	{
		Ar.Serialize(V, Length);
	}
	void ByteOrderSerialize(void* V, int Length)
	{
		Ar.ByteOrderSerialize(V, Length);
	}
};

template<class T>
struct TTagDWI
{
	T& Object;

	TTagDWI( T& InObj )
	:	Object(InObj)
	{}

	friend inline FArchive& operator <<( FArchive& Ar, const TTagDWI<T>& TagObj )
	{
		UnArchive ArDWI(Ar);
		TagObj.Object >> ArDWI;
		return Ar;
	}
};

template<class T>
inline TTagDWI<T> TagDWI( T& Object )
{
	return TTagDWI<T>( Object );
}

inline FArchive& operator<<( FArchive& Ar, DWI::Vector3& Vec )
{
	return Ar << TagDWI(Vec);
}
inline FArchive& operator<<( FArchive& Ar, DWI::AnimRot& Rot )
{
	return Ar << TagDWI(Rot);
}
inline FArchive& operator<<( FArchive& Ar, DWI::AnimVert& Vert )
{
	return Ar << TagDWI(Vert);
}
inline FArchive& operator<<( FArchive& Ar, DWI::JointVert& Vert )
{
	return Ar << TagDWI(Vert);
}
inline FArchive& operator<<( FArchive& Ar, DWI::Placement3& Place )
{
	return Ar << TagDWI(Place);
}

/*-----------------------------------------------------------------------------
	FMeshTri.
-----------------------------------------------------------------------------*/

// Texture coordinates associated with a vertex and one or more mesh triangles.
// All triangles sharing a vertex do not necessarily have the same texture
// coordinates at the vertex.
struct FMeshUV
{
	BYTE U;
	BYTE V;
	friend FArchive &operator<<( FArchive& Ar, FMeshUV& M )
		{return Ar << M.U << M.V;}
};

struct FMeshFloatUV
{
	FLOAT U;
	FLOAT V;
	friend FArchive &operator<<( FArchive& Ar, FMeshFloatUV& M )
		{return Ar << M.U << M.V;}
};

// One triangular polygon in a mesh, which references three vertices,
// and various drawing/texturing information.
struct FMeshTri
{
	_WORD		iVertex[3];		// Vertex indices.
	_WORD		iNormal[3];		// Normal indices.
	FMeshUV		Tex[3];			// Texture UV coordinates.
	_WORD		TextureIndex;	// Source texture index.
	DWORD		PolyFlags;		// Surface flags.
	friend FArchive &operator<<( FArchive& Ar, FMeshTri& T )
	{
		Ar << T.iVertex[0] << T.iVertex[1] << T.iVertex[2];
		Ar << T.iNormal[0] << T.iNormal[1] << T.iNormal[2];
		Ar << T.Tex[0] << T.Tex[1] << T.Tex[2];
		Ar << T.TextureIndex << T.PolyFlags;
		return Ar;
	}
};

/*-----------------------------------------------------------------------------
	LOD Mesh structs.
-----------------------------------------------------------------------------*/

// Compact structure to send processing info to mesh digestion at import time.
struct ULODProcessInfo
{
	UBOOL LevelOfDetail;
	UBOOL NoUVData;
	UBOOL OldAnimFormat;
	INT   SampleFrame;
	INT   MinVerts;
	INT   Style;
};

// LOD-style Textured vertex struct. references one vertex, and 
// contains texture U,V information. 4 bytes.
// One triangular polygon in a mesh, which references three vertices,
// and various drawing/texturing information. 
struct FMeshWedge
{
	_WORD		iVertex;		// Vertex index.
	FMeshUV		TexUV;			// Texture UV coordinates. ( 2 bytes)
	friend FArchive &operator<<( FArchive& Ar, FMeshWedge& T )
	{
		Ar << T.iVertex << T.TexUV;
		return Ar;
	}

	FMeshWedge& operator=( const FMeshWedge& Other )
	{
		// Superfast copy by considering it as a DWORD.
		*(DWORD*)this = *(DWORD*)&Other;
		return *this;
	}	
};

// Extended wedge - floating-point UV coordinates.
struct FMeshExtWedge
{
	_WORD		    iVertex;		// Vertex index.
	_WORD           Flags;          // Reserved 16 bits of flags
	FMeshFloatUV	TexUV;			// Texture UV coordinates. ( 2 DWORDS)
	friend FArchive &operator<<( FArchive& Ar, FMeshExtWedge& T )
	{
		Ar << T.iVertex << T.Flags << T.TexUV;
		return Ar;
	}
};



// LOD-style triangular polygon in a mesh, which references three textured vertices.  8 bytes.
struct FMeshFace
{
	_WORD		iWedge[3];		// Textured Vertex indices.
	_WORD		MaterialIndex;	// Source Material (= texture plus unique flags) index.

	friend FArchive &operator<<( FArchive& Ar, FMeshFace& F )
	{
		Ar << F.iWedge[0] << F.iWedge[1] << F.iWedge[2];
		Ar << F.MaterialIndex;
		return Ar;
	}

	FMeshFace& operator=( const FMeshFace& Other )
	{
		guardSlow(FMeshFace::operator=);
		this->iWedge[0] = Other.iWedge[0];
		this->iWedge[1] = Other.iWedge[1];
		this->iWedge[2] = Other.iWedge[2];
		this->MaterialIndex = Other.MaterialIndex;
		return *this;
		unguardSlow;
	}	
};

// LOD-style mesh material.
struct FMeshMaterial
{
	DWORD		PolyFlags;		// Surface flags.
	INT			TextureIndex;	// Source texture index.
	friend FArchive &operator<<( FArchive& Ar, FMeshMaterial& M )
	{
		return Ar << M.PolyFlags << M.TextureIndex;
	}
};



/*-----------------------------------------------------------------------------
	FMeshVertConnect.
-----------------------------------------------------------------------------*/

// Says which triangles a particular mesh vertex is associated with.
// Precomputed so that mesh triangles can be shaded with Gouraud-style
// shared, interpolated normal shading.
struct FMeshVertConnect
{
	INT	NumVertTriangles;
	INT	TriangleListOffset;
	friend FArchive &operator<<( FArchive& Ar, FMeshVertConnect& C )
		{return Ar << C.NumVertTriangles << C.TriangleListOffset;}
};

struct FVertexUpdate
{
	DWORD Unknown1;
	BYTE Faces;
	BYTE UnknownNum;
	friend FArchive &operator<<( FArchive& Ar, FVertexUpdate& V )
		{return Ar << (BYTE&)V.Unknown1 << V.Faces;}
};

struct FFaceUpdate
{
	DWORD Unknown1;
	DWORD Unknown2;
	_WORD Unknown3;
	friend FArchive &operator<<( FArchive& Ar, FFaceUpdate& F )
		{return Ar << F.Unknown1 << F.Unknown2 << F.Unknown3;}
};

struct FJointInfo
{
	DWI::SkelProp Prop;

	DWORD StartVertIndex;
	DWORD NumJointVerts;
	DWORD NumWeightedJointVerts;

	friend FArchive &operator<<( FArchive& Ar, FJointInfo& J )
	{
		FName JointName = Ar.IsLoading() ? NAME_None : (EName)J.Prop.ID;
		Ar << TagDWI(J.Prop) << J.StartVertIndex << J.NumJointVerts << J.NumWeightedJointVerts << JointName;
		J.Prop.ID = JointName.GetIndex();
		return Ar;
	}
};

struct FJointLoc
{
	FName Name;
	DWORD Index;
	DWI::Placement3 Place;
	friend FArchive &operator<<( FArchive& Ar, FJointLoc& J )
		{return Ar << J.Name << J.Index << J.Place;}
};

struct FJointMod
{
	UClass* Class;
	DWORD JointLocIndex;
	friend FArchive &operator<<( FArchive& Ar, FJointMod& M )
	{
		Ar << M.Class << M.JointLocIndex;
		Ar.Preload(M.Class);
		return Ar;
	}
};

// 116 size
struct FSkelMeshAnimSeq : FMeshAnimSeq, DWI::SkelAnimSequence
{
	virtual DWI::AnimSequence* GetInfo()
	{
		return static_cast<DWI::SkelAnimSequence*>(this);
	}

	virtual DWI::AnimSequence* GetInfo() const
	{
		return static_cast<DWI::SkelAnimSequence*>((FSkelMeshAnimSeq*)this);
	}

	virtual const void* UserData() const
	{
		return static_cast<FMeshAnimSeq*>((FSkelMeshAnimSeq*)this);
	}

	friend FArchive &operator<<( FArchive& Ar, FSkelMeshAnimSeq& S )
		{return Ar << S.Name << S.Group << S.Notifys << TagDWI(*(DWI::SkelAnimSequence*)S.GetInfo());}
};

// 68 size
struct FVertMeshAnimSeq : FMeshAnimSeq, DWI::VertAnimSequence
{
	virtual DWI::AnimSequence* GetInfo()
	{
		return static_cast<DWI::VertAnimSequence*>(this);
	}

	virtual DWI::AnimSequence* GetInfo() const
	{
		return static_cast<DWI::VertAnimSequence*>((FVertMeshAnimSeq*)this);
	}

	virtual const void* UserData() const
	{
		return static_cast<FMeshAnimSeq*>((FVertMeshAnimSeq*)this);
	}

	friend FArchive &operator<<( FArchive& Ar, FVertMeshAnimSeq& V )
		{return Ar << V.Name << V.Group << V.Notifys << TagDWI(*(DWI::VertAnimSequence*)V.GetInfo());}
};

template<class T>
struct FAnimDataSet
{
	TLazyArray<T> Base; // per bone
	TLazyArray<T> Data; // per frame per bone (pos, rot)
	TLazyArray<BYTE> Bones;
	TLazyArray<_WORD> Delimiter;

	void Load()
	{
		Base.Load();
		Data.Load();
		Bones.Load();
		Delimiter.Load();
	}

	friend FArchive& operator<<(FArchive& Ar, FAnimDataSet& AnimDataSet)
	{
		return Ar << AnimDataSet.Base << AnimDataSet.Data << AnimDataSet.Bones << AnimDataSet.Delimiter;
	}
};

class ENGINE_API UAnimData : public UObject
{
	DECLARE_CLASS(UAnimData,UObject,0,Engine);

	TLazyArray<FSkelMeshAnimSeq> SkelAnims;
	TLazyArray<FVertMeshAnimSeq> VertAnims;

	DWI::SkelNode *SkelProto;

	FAnimDataSet<DWI::AnimRot> SkelAnimDataSet;

	FAnimDataSet<DWI::Vector3> RootMotionDataSet;

	TLazyArray<_WORD> VertInds;
	TLazyArray<FLOAT> VertScales;

	FAnimDataSet<DWI::AnimVert> VertAnimDataSet;

	UAnimData();
	void Serialize( FArchive& Ar );

	void Load();

private:
	void SetPointers();
	void SetRotPointers();
	void SetTransPointers();
	void SetVertPointers();
};

class ENGINE_API UAnimState : public UObject, public DWI::AnimState
{
	DECLARE_CLASS(UAnimState,UObject,0,Engine);

	UAnimState();
	UAnimState( class USkelMesh* SMesh );
};

class ENGINE_API UMRMMeshData
{
public:
	// FVertexUpdate, FFaceUpdate
	
	INT Unknown1;
	INT Unknown2;
	TArray<FVertexUpdate> VertexUpdates; // 8 bytes, but serializes 1
	TArray<FFaceUpdate> FaceUpdates; // 10 bytes

	static UMRMMeshData* Create(UMesh* Mesh)
	{
		return new UMRMMeshData();
	}

	virtual ~UMRMMeshData()
	{
	}

	virtual void Serialize( FArchive& Ar );
	virtual INT Size();
	virtual void CreateActorData(UMesh* Mesh);
	virtual INT NumVerts();
	virtual void Unk5();
	virtual void Unk6();
	virtual void Unk7();
	virtual INT UpdateSomeNum();
};

class ENGINE_API UMRMActorData : public UObject
{
	DECLARE_CLASS(UMRMActorData,UObject,0,Engine);

	UMesh* Mesh;
	INT Smoothing; // same as UMesh::Smoothing
	INT m_iUnusedCount;
	INT m_iNumFaces; // maybe, could be NumTris
	INT m_iNumVertices;
	TRefArray<FMeshTri> Tris;

	void SetResolution( AActor* Owner, INT Resolution ) {}
	void SetResolution( AActor* Owner, FLOAT Resolution ) {}
	FLOAT IdealNumVerts( AActor* Owner, FLOAT );
	void SetMesh( UMesh* Mesh );

	TRefArray<FMeshTri> GetTris()
	{
		return Tris; // why does this return m_iNumFaces as Num?
	}

	UMRMActorData()
	{
		Mesh = NULL;
		Smoothing = 0;
		m_iUnusedCount = 0;
		m_iNumFaces = 0;
		m_iNumVertices = 0;
		//UMRMActorData::pActorMeshGarbage = 
	}

	static void InitSubsystem() {}
	static void SetQuality(FLOAT) {}
};

/*-----------------------------------------------------------------------------
	UMesh.
-----------------------------------------------------------------------------*/

//
// A mesh, completely describing a 3D object (creature, weapon, etc) and
// its animation sequences.  Does not reference textures.
//
class ENGINE_API UMesh : public UPrimitive
{
	DECLARE_ABSTRACT_CLASS(UMesh,UPrimitive,0,Engine)

	// Objects.
	TLazyArray<FMeshTri>			Tris; // _Tris
	TArray<UTexture*>				Textures;
	TArray<FLOAT>					TextureLOD;

	// Counts.
	UMRMMeshData* MRMMeshData;
	INT Verts; // num
	INT Normals; // num

	BYTE Smoothing; // same as UMRMActorData::Smoothing
	DWORD Unknown;
	DWORD Flags; // 1: AnimChannelSpec.Move == 2, 4: AnimChannelSpec.bStack, 6: !AnimChannelSpec.bLoop, 8: AnimChannelSpec.bModulate

	class UAnimData* AnimData;

	// UObject interface.
	UMesh();
	void Serialize( FArchive& Ar );

	// UMesh interface.
	virtual FCoords GetCoords(class FCoords const &,class AActor const *) const;
	virtual UTexture* GetTexture( INT Count, AActor* Owner );
	virtual INT SetTexture( INT Index, UTexture* NewTexture );
	virtual void SetOrigin( FVector PosOrigin, FRotator RotOrigin ) {}
	virtual void SetScale( FVector NewScale ) {}
	virtual void GetFrame( FVector* Verts, INT Size, FCoords Coords, AActor* Owner, FSceneNode* Frame ) = 0;
	virtual void GetFrameVU0( FVector* Verts, INT Size, FCoords Coords, AActor* Owner, FSceneNode* Frame ) = 0;
	virtual void CreateNormalIndices(int);
	virtual int FrameVerts( AActor* Owner ) const;
	virtual float ResQuality(class AActor *) const;
	virtual void SetResolution( AActor* Owner, int Resolution );
	virtual void SetResolution( AActor* Owner, float Resolution );
	virtual FMeshAnimSeq* GetAnimSeq( FName SeqName );
	virtual FMeshAnimSeq* GetAnimSeq( INT Index );
	virtual int GetNumAnimSeqs();
	virtual TRefArray<FMeshTri> GetTris( AActor* Owner );
	virtual int MemorySize() const;
};

/*-----------------------------------------------------------------------------
	USkelMesh.
-----------------------------------------------------------------------------*/

//
// A SkelMesh, completely describing a 3D object (creature, weapon, etc) and
// its animation sequences.  Does not reference textures.
//
class ENGINE_API USkelMesh : public UMesh
{
	DECLARE_CLASS(USkelMesh,UMesh,0,Engine)

	DWI::SkelNode* SkelProto;
	TArray<FJointInfo> Joints;
	TArray<FJointLoc> JointLocs;
	TLazyArray<DWI::JointVert> JointVerts;
	TArray<FJointMod> Modifiers;
	USkelMesh* ParentMesh;
	DWI::Placement3 Origin;

	enum EGrid
	{
		SkelGrid_ZERO,
	};
	
	// Constructors.
	USkelMesh( EGrid Grid, INT NodesY, INT NodesX, FLOAT DistY, FLOAT DistX, DWORD PolyFlags, INT NumTextures );
	USkelMesh( INT NumTris, INT NumVerts, INT NumJointVerts, INT NumJoints, INT NumTextures );
	USkelMesh();

	//  UObject interface.
	void Serialize( FArchive& Ar );
	void Destroy();

	// UPrimitive collision interface.
	virtual UBOOL LineCheck
	(
		FCheckResult	&Result,
		AActor			*Owner,
		FVector			End,
		FVector			Start,
		FVector			Extent,
		DWORD           ExtraNodeFlags
	);
	virtual FBox GetRenderBoundingBox( const AActor* Owner, UBOOL Exact );

	//  UMesh interface.
	//USkelMesh( INT NumPolys, INT NumVerts, INT NumFrames );

	virtual void SetOrigin( FVector PosOrigin, FRotator RotOrigin );
	virtual void SetScale( FVector Scale );
	virtual void GetFrame( FVector* Verts, INT Size, FCoords Coords, AActor* Owner, struct FSceneNode* Frame );
	virtual void GetFrameVU0( FVector* Verts, INT Size, FCoords Coords, AActor* Owner, struct FSceneNode* Frame ) {}
	virtual void CreateNormalIndices(int);
	virtual struct FMeshAnimSeq* GetAnimSeq( FName SeqName );
	virtual struct FMeshAnimSeq* GetAnimSeq( INT Index );
	virtual INT GetNumAnimSeqs();
	virtual INT MemorySize() const;

	UAnimState* CreateAnimState( AActor* Owner );
	void Load();

	DWI::Placement3 ToActor( const AActor* Owner ) const;

	INT JointIndex( FName Name, DWI::Placement3* Place ) const;
	INT JointLocIndex( FName Name ) const;
	INT GetAnimSeqIndex( FName SeqName );

	friend class UEditorEngine;

protected:
	void SetSkelProps();
	void CreateDummySkel();
};

#if SUPPORTS_PRAGMA_PACK
#pragma pack (pop)
#endif

/*----------------------------------------------------------------------------
	The End.
----------------------------------------------------------------------------*/
