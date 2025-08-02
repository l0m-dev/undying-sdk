/*=============================================================================
	UnAnim.h: 

	Revision history:
		* Created by Erik de Neve
		* Moved FMeshAnimNotify/FMeshAnimSeq from UnMesh.h to UnAnim.h
=============================================================================*/

#if SUPPORTS_PRAGMA_PACK
#pragma pack(push,OBJECT_ALIGNMENT)
#endif

/*-----------------------------------------------------------------------------
	FMeshAnimNotify.
-----------------------------------------------------------------------------*/

// An actor notification event associated with an animation sequence.
struct FMeshAnimNotify
{
	FLOAT	Time;			// Time to occur, 0.0-1.0.
	FName	Function;		// Name of the actor function to call.
	FName	Args;			// Args for the function.
	friend FArchive &operator<<( FArchive& Ar, FMeshAnimNotify& N )
		{return Ar << N.Time << N.Function << N.Args;}
	FMeshAnimNotify()
		: Time(0.0), Function(NAME_None), Args(NAME_None) {}
};

/*-----------------------------------------------------------------------------
	FMeshAnimSeq.
-----------------------------------------------------------------------------*/

// Information about one animation sequence associated with a mesh,
// a group of contiguous frames.
struct FMeshAnimSeq
{
	FName					Name;		// Sequence's name.
	FName					Group;		// Group.
	TArray<FMeshAnimNotify> Notifys;	// Notifications.

	virtual ~FMeshAnimSeq() {}
	virtual DWI::AnimSequence* GetInfo() { return NULL; }
	virtual DWI::AnimSequence* GetInfo() const { return NULL; }

	friend FArchive &operator<<( FArchive& Ar, FMeshAnimSeq& S )
		{return Ar << S.Name << S.Group << S.Notifys;}
	FMeshAnimSeq()
		: Name(NAME_None), Group(NAME_None), Notifys() {}
};

#if SUPPORTS_PRAGMA_PACK
#pragma pack (pop)
#endif

/*----------------------------------------------------------------------------
	The End.
----------------------------------------------------------------------------*/
