/*=============================================================================
	DWI.h: DreamWorks Interactive library public header file.
	Copyright 1997-1999 DreamWorks Interactive, Inc. All Rights Reserved.

	Revision history:
		* Created by DreamWorks Interactive
=============================================================================*/

#ifndef _INC_DWI
#define _INC_DWI

#include <math.h>
#include <algorithm>
#include <list>
#include <cstring>
#include <float.h> // for _finite
#include <cstdio>

#if ((defined(_MSVC_LANG) && _MSVC_LANG == 199711L) && __cplusplus == 199711L)
#define CPP_98 1
#endif

#ifdef _MSC_VER
#pragma warning(disable: 4244) /* conversion from 'double' to 'float', possible loss of data*/
#pragma warning(disable: 4275) /* non dll-interface class used as base for dll-interface class */
#pragma warning(disable: 4251) /* class 'type' needs to have dll-interface to be used by clients of class 'type2' */
#pragma warning(disable: 4595) /* non-member operator new or delete functions may not be declared inline */
#pragma warning(disable: 4297) /* assumed not to throw an exception but does */

#pragma warning(disable: 4324) /* structure was padded due to alignment specifier */
#pragma warning(disable: 4456) /* declaration of 'type' hides previous local declaration */
#pragma warning(disable: 4457) /* declaration of 'type' hides function parameter */
#pragma warning(disable: 4458) /* declaration of 'type' hides class member */
#pragma warning(disable: 4459) /* declaration of 'type' hides global declaration */
#pragma warning(disable: 4505) /* unreferenced function with internal linkage has been removed */
#pragma warning(disable: 4100) /* unreferenced formal parameter */

#endif

#if _DEBUG
#include <stdexcept>
#endif

#if _MSC_VER
#define DLL_IMPORT	__declspec(dllimport)	/* Import function from DLL */
#define DLL_EXPORT  __declspec(dllexport)	/* Export function to DLL */
#elif __GNUG__
#define DLL_IMPORT
#define DLL_EXPORT
#else
#error Unknown Compiler
#endif

// API definition.
#ifndef DWI_API
#define DWI_API DLL_IMPORT
#endif

// Unicode or single byte character set mappings.
#ifdef _UNICODE
#ifndef _TCHAR_DEFINED
typedef unsigned short  TCHAR;
#endif
#undef TEXT
#define TEXT(s) L##s
#else
#ifndef _TCHAR_DEFINED
typedef char  TCHAR;
#endif
#undef TEXT
#define TEXT(s) s
#endif

#define DECLARE_DWI_CLASS( TClass, TSuperClass ) \
public: \
	/* Identification */ \
	private: static VClass _Class; public: \
	typedef TSuperClass Super;\
	static VClass const& Class() \
		{ return _Class; } \
	static TClass* Cast(VObject* Object) \
		{ return (TClass*)_Class.Cast(Object); } \
	virtual VClass const& ObjClass() const \
		{ return Class(); }

#define IMPLEMENT_DWI_CLASS(TClass) \
	VClass TClass::_Class \
	( \
		&TClass::Super::Class(), \
		#TClass+1, \
		sizeof(TClass) \
	);

#define IMPLEMENT_BASE_DWI_CLASS(TClass) \
	VClass TClass::_Class \
	( \
		NULL, \
		#TClass+1, \
		sizeof(TClass) \
	);

#include "DWI_Math.h"

namespace DWI
{
	// System class
	class DWI_API System
	{
	public:
		virtual void* Malloc(unsigned int Count, const char* Tag = "")
		{
			return malloc(Count);
		}
		virtual void Free(void* Original)
		{
			delete Original;
		}

		virtual void* StackMark() = 0;
		virtual void* StackAlloc(unsigned int AllocSize) = 0;
		virtual void StackRelease(void* InMark) = 0;

		virtual void FailAssert(const char* Expr, const char* File, int Line)
		{
			Debug("%s(%d): Assert failed: '%s'", File, Line, Expr);
			__debugbreak();
		}

		void Debug(const char* Msg, ...)
		{
#if _DEBUG
			// todo:
#endif
		}
	};

	class VObject;
	class SkelNode;

	DWI_API extern System* GSystem;

	template< class T > T* Cast(class VObject* Src)
	{
		return (T*)T::Class().Cast(Src);
	}

	enum ECombine
	{
		COMBINE_Replace         =0,
		COMBINE_Stack           =1,
		COMBINE_Modulate        =2,
		COMBINE_MAX             =3,
	};
	enum EMovement
	{
		MOVE_None               =0,
		MOVE_Velocity           =1,
		MOVE_Anim               =2,
		MOVE_AnimAbs            =3,
		MOVE_MAX                =4,
	};

	template<class T>
	class array_base
	{
	public:
		T* Data;
		int ArrayNum;

		// Constructors
		array_base() : Data(NULL), ArrayNum(0)
		{
		}
		array_base(T* InData, int InNum) : Data(InData), ArrayNum(InNum)
		{
		}
		explicit array_base(int InNum) : Data((T*)GSystem->Malloc(sizeof(T) * InNum)), ArrayNum(InNum)
		{
		}

		void Free()
		{
			GSystem->Free(Data);
			Data = NULL;
			ArrayNum = 0;
		}

		T& operator[](int index)
		{
			return Data[index];
		}

		const T& operator[](int index) const
		{
			return Data[index];
		}
	};

	template<class T>
	class array : public array_base<T>
	{
	public:
		array() : array_base<T>()
		{
		}

		array(T* InData, int InNum) : array_base<T>(InData, InNum)
		{
		}

		explicit array(int InNum) : array_base<T>(InNum)
		{
		}

		void Copy(array FromArray)
		{
			for( int i = 0; i < FromArray.ArrayNum; i++ )
				(*this)[i] = FromArray[i];
		}

		array Dup()
		{
			array DupArray(this->ArrayNum);
			DupArray.Copy(*this);
			return DupArray;
		}

		array Segment(int Start)
		{
			return array(&(*this)[Start], this->ArrayNum - Start);
		}

		array Segment(int Start, int Num)
		{
			return array(&(*this)[Start], Num);
		}
	};

	template<class T>
	class const_ptr
	{
	public:
		// Constructor
		const_ptr(const T* ptr = NULL) : Data(ptr) {}

		const T* get() const {
			return Data;
		}

		const T& operator*() const {
			return *Data;
		}

		const T* operator->() const {
			return Data;
		}

		const_ptr& operator=(const T* ptr) {
			Data = ptr;
			return *this;
		}

	private:
		const T* Data;
	};

	class Archive
	{
	public:
		bool bReading; // fread/fwrite

		virtual ~Archive() {}
		virtual void Serialize(void* V, int Length) = 0;
		virtual void ByteOrderSerialize(void* V, int Length) = 0;
	};

	class DWI_API ArchiveDWI : public Archive
	{
	public:
		struct FileIOData
		{
			FILE* File;
			int* pcData;
			bool bReading; // rb/wb mode

			FileIOData(const char* Filename, bool bReading) : bReading(bReading)
			{
				File = fopen(Filename, bReading ? "rb" : "wb");
				pcData = NULL;
			}

			~FileIOData()
			{
				if( File )
					fclose(File);
				File = NULL;
				pcData = NULL;
			}
		} *pFileIOData; // 12

		virtual ~ArchiveDWI() {}
		virtual void Serialize(void* V, int Length) {}
		virtual void ByteOrderSerialize(void* V, int Length) {}

		ArchiveDWI(const char* Filename, bool bReading)
		{
			pFileIOData = new FileIOData(Filename, bReading);
			this->bReading = bReading;
		}
	};

	struct DWI_API AnimRot
	{
		signed short X;
		signed short Y;
		signed short Z;

		AnimRot()
		{
		}
		AnimRot(const Rotate3& Rot)
		{
			float sign = Rot.W >= 0 ? 1.0 : -1.0;

			X = Round(Rot.X * ToPack) * sign;
			Y = Round(Rot.Y * ToPack) * sign;
			Z = Round(Rot.Z * ToPack) * sign;
		}
		AnimRot(const Vector3& Vec)
		{
			X = (signed short)Round(Vec.X * ToPack);
			Y = (signed short)Round(Vec.Y * ToPack);
			Z = (signed short)Round(Vec.Z * ToPack);
		}

		Rotate3 Rotation() const;
		Vector3 Vector() const;

		void operator>>(Archive& Ar);

	protected:
		static const float ToPack;
		static const float FromPack;
	};

	struct DWI_API AnimVert
	//
	// A normalised vector value (-1..+1) compressed to 10-bits per component.
	// Can represent translation vectors, or rotations.
	//
	{
		int X:10, Y:10, Z:10;
		unsigned long Shift: 2;

		// Constructors.

		inline AnimVert()
		{}

		// Construct from vector, with additional scale.
		AnimVert(const Vector3& v, float InvScale)
		{
			Init(v, InvScale);
		}

		// Conversions.

		// Convert back to Vector, with additional scale.
		inline Vector3 Vector(float Scale) const
		{
			Scale /= (BASE_SCALE<<Shift);
			return Vector3(X * Scale, Y * Scale, Z * Scale);
		}

		// Functions.

		void operator>>(Archive& Ar);

	protected:

		enum { BASE_SCALE = 1 };

		void Init(const Vector3& V, float InvScale);

		inline int IntVal(float f)
		{
			int i = Round(f);
			return i;
		}

		static inline int MaxVal()
		{
			return (1<<9)-1;
		}
	};

	class DWI_API VClass
	{
	public:
		VClass(const VClass* parent, const char* name, int size) : _pParent(parent), _Name(name), _Size(size)
		{

		}

		VObject* Cast(VObject*) const;

		const char* Name() const { return _Name; }
		int Size() const { return _Size; }
		const VClass* pParent() const { return _pParent; }

	private:
		const VClass* _pParent;
		const char* _Name;
		const int _Size;
	};

	class DWI_API VObject // size 4
	{
		DECLARE_DWI_CLASS(VObject, void)

		virtual ~VObject()
		{
			
		}

		VObject();
	};

	class DWI_API AnimEnviron
	{
	public:
		Vector3 gravity;
		Vector3 wind;
		void* WorldGeom; // array<DWI::Plane>? or list

		AnimEnviron()
		{
			gravity = Vector3::Zero;
			wind = Vector3::Zero;
			WorldGeom = NULL;
		}

		void AddBoundingPlane(const Plane& Plane)
		{

		}

		void ClearBoundingPlanes()
		{

		}
	};

	struct JointVert
	{
		Vector3 Loc;
		short VertIndex;
		unsigned short Weight;

		void operator>>(Archive& Ar)
		{
			Loc >> Ar;

			Ar.ByteOrderSerialize(&VertIndex, 2);
			Ar.ByteOrderSerialize(&Weight, 2);
		}
	};

	// A node in the command list
	struct AnimCommandNode
	{
		AnimCommandNode* Next;
		AnimCommandNode* Prev;
		class AnimCommand* Command;
	};

	// The command list container
	struct AnimCommandList
	{
		char Flags;
		AnimCommandNode* Sentinel;
		int Count;

		static AnimCommandList* CreateAnimCommandList();

		void push_back(AnimCommand* command)
		{
			if( !command )
				return;

			AnimCommandNode* newNode = new AnimCommandNode;
			if( !newNode )
				return;

			newNode->Command = command;

			AnimCommandNode* sentinel = Sentinel;
			AnimCommandNode* lastNode = sentinel->Prev;

			newNode->Next = sentinel;
			newNode->Prev = lastNode;
			lastNode->Next = newNode;
			sentinel->Prev = newNode;

			Count++;
		}

		void insert(AnimCommandNode* node, AnimCommand* command)
		{
			if( !node || !command )
				return;

			AnimCommandNode* newNode = new AnimCommandNode;
			if( !newNode )
				return;

			newNode->Command = command;

			AnimCommandNode* prevNode = node->Prev;

			newNode->Next = node;
			newNode->Prev = prevNode;
			prevNode->Next = newNode;
			node->Prev = newNode;

			Count++;
		}

		void remove(AnimCommandNode* node)
		{
			AnimCommandNode* prevNode = node->Prev;
			AnimCommandNode* nextNode = node->Next;

			prevNode->Next = nextNode;
			nextNode->Prev = prevNode;

			delete node;

			Count--;
		}
	};

	// Iterator for AnimCommandList
	class AnimCommandIterator
	{
	private:
		AnimCommandList* List;
		AnimCommandNode* CurrentNode;
		int Index;

	public:
		AnimCommandIterator(AnimCommandList* InList)
		: List(InList)
		, CurrentNode(InList ? InList->Sentinel->Next : NULL)
		, Index(0)
		{}

		void operator++()
		{
			CurrentNode = CurrentNode->Next;
			Index++;
		}

		DWI::AnimCommand* operator*() const
		{
			return CurrentNode->Command;
		}

		DWI::AnimCommand* operator->() const
		{
			return CurrentNode->Command;
		}

		AnimCommandNode* GetNode() const
		{
			return CurrentNode;
		}

		int GetIndex() const
		{
			return Index;
		}

		operator bool() const
		{
			return CurrentNode && CurrentNode != List->Sentinel;
		}

		void RemoveCurrent()
		{
			AnimCommandNode* NodeToRemove = CurrentNode;

			CurrentNode = CurrentNode->Prev;

			if( List )
				List->remove(NodeToRemove);

			Index--;
		}
	};

	class DWI_API AnimState
	{
	public:
		const TCHAR* MeshName;
		SkelNode* pSkeleton; // used in GetFrame, set in ApplyAnim
		SkelNode* JointSkel; // offset from pSkeleton (by 1)
		SkelNode* pMeshSkeleton; // set in costructor, from Mesh->SkelProto (AnimData->SkelProto)
		array<Vector3> AnimVerts;
		array<JointVert> JointVerts;
		AnimCommandList* pCommands; // CPP_98: undying used std::list*
		bool IsAnimating; // is animating? bNeedsUpdate?
		bool bNeedsJointWorldTransUpdate; // set in ApplyAnim
		float DrawScale;
		AnimEnviron AnimEnv;
		array<Transform3> JointWorldTrans;
		void* Mesh;
		bool bNeedsSkelPlacementUpdate;
		float AnimTimeSeconds;

		AnimState();
		AnimState(const TCHAR*, class SkelNode*, array<JointVert>);

		~AnimState();

#if !CPP_98 && UNDYING_COMPAT
		AnimState(const AnimState&) = delete;
		AnimState& operator=(const AnimState&) = delete;
#endif

		void Step(float DeltaTime);
		void Apply(bool bForce);
		void AddCommand(AnimCommand* Command);
		bool RemoveCommand(AnimCommand* Command);
		void RemoveCommands(const VClass& Class);
		AnimCommand* FindCommand(const VClass& Class, int Count = 0);

		// Templated wrapper function
		template< class T > T* FindCommand(int Count = 0)
		{
			return static_cast<T*>(FindCommand(T::Class(), Count));
		}

		void ResetFade(char AnimType);

		array<Transform3> GetJointWorldTrans();
		Transform3 GetRootTrans() const;

		bool IsResting() const;
		bool NeedEnviron() const;

		void AnimBox(Box&, array<bool>, bool);
		void GetWorldVerts(char*, int , int ,array<bool>, const Transform3&);

	protected:
		void ComputeWorldTrans();
	};

	class DWI_API AnimCommand : public VObject // size 28
	{
		DECLARE_DWI_CLASS(AnimCommand, VObject)

		virtual void Step(float DeltaTime);
		virtual void Apply();
		virtual void ResetFade();
		virtual void AnimBox(Box&,array<bool>,bool);
		virtual void GetWorldVerts(char *,int,int,array<bool>,Transform3 const &);
		virtual bool IsResting() const;
		virtual bool NeedEnviron() const;
		virtual char AnimType() const;
		virtual bool Absolute() const;
		virtual bool OverrideMod() const;
		virtual bool Stacking() const;
		virtual bool Finished() const;
		virtual void Debug();

		bool Active() const;

		float TimeSeconds;
		array<unsigned char> CommandSpec; // for serializing, contains entire AnimChannelSpecSerializer (including vtable)
		AnimState& AnimState;
		int Modulate;
		float time;

		virtual ~AnimCommand()
		{
			CommandSpec.Free();
		}

	protected:
		AnimCommand(DWI::AnimState& AnimState, int Modulate) : AnimState(AnimState), Modulate(Modulate) 
		{
			TimeSeconds = 0.0;
			time = 0.0;
		}
	};

	class DWI_API AnimSequence
	{
	public:
		int numFrames;
		float playbackRate; // Rate
		int numKeyQuats;

		virtual ~AnimSequence() {}
		virtual const void* UserData() const { return NULL; }
		virtual char AnimType() const { return 0; }
	};

	class DWI_API SkelAnimSequence : public AnimSequence
	{
	public:
		AnimRot* BasePose;
		AnimRot* Rotations;
		unsigned char* RotationBones;
		unsigned short* Delimiter;
		float rotationScale;
		int RootMotionBaseCount;
		Vector3* RootMotionBase;
		Vector3* RootMotionMoves;
		unsigned char* RootMotionBones;
		unsigned short* RootMotionDelimiter;
		bool Moving;
		Placement3 MovePlace;
		DWI::SkelNode* SkelProto;

		virtual const void* UserData() const { return NULL; }

	protected:
		virtual char AnimType() const { return 'S'; }

	public:
		void operator>>(Archive& Ar);
	};

	class DWI_API VertAnimSequence : public AnimSequence
	{
	public:
		unsigned short* VertInds;
		AnimVert* VertBasePose;
		AnimVert* VertMoves;
		unsigned char* KeyDeltaVert;
		unsigned short* Delimiter;
		float* VertScales;
		float Scale;

		virtual const void* UserData() const { return NULL; }

	protected:
		virtual char AnimType() const { return 'V'; }

	public:
		void operator>>(Archive& Ar);
	};

	struct AnimChannelSpec
	{
		AnimSequence* AnimSeq;
		const TCHAR* AnimName;
		bool bLoop;
		bool bModulate;
		bool bOverrideTarget;
		bool bStack;
		unsigned char move;
		char JointIndex;
		char LeftBallJointIndex;
		float Amplitude; // for sound
		float Rate; // 1.0
		float AnimTimescale; // 0 = default, 1.0 when used to play turn left/right animation in rotateToView, 10 = slow, 0.1 = fast
		float TweenTime;
		float ChannelElapsedTime; // only for morph anims? used for replication and restarting channels, set from Channel->ElapsedTime
		array<unsigned char> SoundAnimData; // for execPlayAnimSound

		AnimChannelSpec()
		{
			AnimSeq = NULL;
			AnimName = TEXT("");
			bLoop = false;
			bModulate = false;
			bOverrideTarget = false;
			bStack = false;
			move = MOVE_Anim;
			JointIndex = 0;
			LeftBallJointIndex = 0;
			Amplitude = 1.0;
			Rate = 1.0;
			AnimTimescale = 0.0;
			TweenTime = -1.0;
			ChannelElapsedTime = -1.0;
		}
	};

	struct BodyTarget
	{
		enum EBodyTargetType
		{
			BT_None,
			BT_Pos,
			BT_Rot,
		};

		EBodyTargetType Type;
		DWI::Rotate3 Rot;

        BodyTarget()
        {
			Type = BT_None;
        }

		BodyTarget(const DWI::Vector3& InPos)
		{
			Type = BT_Pos;
			Rot = VRotate3(InPos);
		}

		BodyTarget(const DWI::Rotate3& InRot)
		{
			Type = BT_Rot;
			Rot = InRot;
		}
	};

	struct DWI_API SkelTargetSpec
	{
		int Joint;
		Vector3 JointLoc;
		BodyTarget Target;
		bool bOverrideAnim;
		bool bPersistent;
		bool bIgnoreConstraints;

		SkelTargetSpec();

		SkelTargetSpec& SetIgnoreConstraints(bool bIgnoreConstraints);
		SkelTargetSpec& SetJoint(int Joint);
		SkelTargetSpec& SetJointLoc(Vector3 JointLoc);
		SkelTargetSpec& SetOverrideAnim(bool bOverrideAnim);
		SkelTargetSpec& SetPersistent(bool bPersistent);
		SkelTargetSpec& SetTarget(BodyTarget Target);
	};

	class DWI_API AnimChannel : public AnimCommand // size: 96
	{
		DECLARE_DWI_CLASS(AnimChannel, AnimCommand)

		AnimChannel(DWI::AnimState& _AnimState, const AnimChannelSpec& _Spec);

		AnimChannelSpec Spec;
		float AnimSpeed;
		float ElapsedTime; // AnimFrame
		float FadeTime; // 1.0
		float OldElapsedTime;
		float OldFadeTime; // 1.0
		bool bSaved;

		void Step( float DeltaTime );
		void Apply();
		void ResetFade();
		char AnimType() const;
		bool Absolute() const;
		bool OverrideMod() const;
		bool Stacking() const;
		bool Finished() const;

		void Reset();
		float FadeTimeRemaining() const;
		int CycleFrames() const;
		float CycleRate() const;
		float FramePosStart( int Pos ) const;

		float SequencePos(float) const;
		
		static AnimChannel* Add( DWI::AnimState& AnimState, const AnimChannelSpec& Spec );
		static AnimChannel* Find( DWI::AnimState& AnimState, const AnimSequence* Seq );
		static bool GetMovementRate( DWI::AnimState&, EMovement Movement, DWI::Placement3* Place );
		static void AdjustForVelocity( DWI::AnimState& AnimState, const Vector3& Move );

	protected:
		virtual void SaveCurPose();
		virtual void ApplySpecific();
		virtual float StateDistance( float NewPos );
		virtual void SaveState();
		virtual void RestoreState();

		float GetFadeValue() const;
	};

	struct RotCacheElem
	{
		Rotate3 Rotate;
        float FramePercentage;
		Dir3 Dir;
		float fMaybePosScale;

		Rotate3 SavedRotate;

		Rotate3 GetValue(float TargetCachePos)
		{
			return Rotate * Rotate3(Dir, (TargetCachePos - FramePercentage) * fMaybePosScale);
		}
	};

	struct TransCacheElem
	{
		Vector3 PrevVec;
		Vector3 CurrentVec;

		Vector3 SavedTranslation;

		Vector3 GetValue(float TargetCachePos)
		{
			return CurrentVec * TargetCachePos + PrevVec;
		}
	};

	class DWI_API SkelAnimChannel : public AnimChannel // size: 172
	{
		DECLARE_DWI_CLASS(SkelAnimChannel, AnimChannel)

		SkelAnimChannel(DWI::AnimState& _AnimState, const AnimChannelSpec& _Spec);
		~SkelAnimChannel();

		SkelAnimSequence* SkelAnimSeq;
		array<SkelNode*> Nodes;
		array<SkelNode*> TransNodes;
		array<bool> AffectedBones;
		SkelNode* LeftBallNode;
		SkelNode* LeftBallProto;
		float TargetCachePos;
		int CurrentFrameIndex;
		array<RotCacheElem> SavedRotations;
		array<TransCacheElem> SavedTranslations;
		array<Rotate3> StateRots;
		array<Vector3> StateTrans;

		void ApplySpecific();
		float StateDistance( float NewPos );
		void SaveState();
		void RestoreState();

		bool GetMovementRate( Placement3* Place ) const;

	protected:
		void SaveCurPose();
		void AdvanceCache();
		void ResetCache();
		void SetCachePos( float NewPos );
		const Rotate3& RotSaved( int Index ) const;
		const Vector3& TransSaved( int Index ) const;
		Placement3 MoveSaved() const;
		Rotate3 RotCur( int Index );
		Vector3 TransCur( int Index );
		Placement3 SaveMoveCur();

		Vector3 ExtraTranslation( int Index ) const;
	};

	class DWI_API VertAnimChannel : public AnimChannel // size 124
	{
		DECLARE_DWI_CLASS(VertAnimChannel, AnimChannel)

		VertAnimChannel(DWI::AnimState& _AnimState, const AnimChannelSpec& _Spec);
		~VertAnimChannel();

		VertAnimSequence* VertAnimSeq;
		float TargetCachePos;
		int CurrentFrameIndex;
		array<TransCacheElem> SavedTranslations;
		array<Vector3> StateTrans;

		void ApplySpecific();
		float StateDistance( float NewPos );
		void SaveState();
		void RestoreState();

	protected:
		void SaveCurPose();
		void AdvanceCache();
		void ResetCache();
		void SetCachePos( float NewPos );
		const Vector3& VertSaved( int Index );
		Vector3 VertCur( int Index );
		const Vector3& SaveVertCur( int Index );
	};

	class DWI_API SkelTarget : public AnimCommand // size 28
	{
		DECLARE_DWI_CLASS(SkelTarget, AnimCommand)

		static SkelTarget* Add(DWI::AnimState& AnimState, const SkelTargetSpec& Spec);
		static void Clear(DWI::AnimState& AnimState, int Joint);

	protected:
		SkelTarget(DWI::AnimState& AnimState) : AnimCommand(AnimState, 3)
		{

		}
	};

	class SkelTargetPriv : public SkelTarget // size: 100
	{
		DECLARE_DWI_CLASS(SkelTargetPriv, SkelTarget)

		SkelTargetSpec Spec;
		array<SkelNode*> Nodes;
		DWI::SkelNode* LastNode;
		float CumulativeLen;
		array<DWI::Rotate3> RelativeRotations;
		array<Rotate3> unkRots2;

		SkelTargetPriv(DWI::AnimState& AnimState, const SkelTargetSpec& Spec);

		virtual void Apply();
		virtual char AnimType() const { return 'S'; }
		virtual bool Finished() const;

		virtual int GetJoint()
		{
			return Spec.Joint;
		}

		static bool SkelTargetsEnabled;
	};
}

#include "DWI_SkelNode.h"

#endif
