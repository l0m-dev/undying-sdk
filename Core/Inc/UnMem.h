/*=============================================================================
	UnMem.h: FMemStack class, ultra-fast temporary memory allocation
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.

	Revision history:
		* Created by Tim Sweeney
=============================================================================*/

/*-----------------------------------------------------------------------------
	Globals.
-----------------------------------------------------------------------------*/

// Enums for specifying memory allocation type.
enum EMemZeroed {MEM_Zeroed=1};
enum EMemOned   {MEM_Oned  =1};

/*-----------------------------------------------------------------------------
	FMemStack.
-----------------------------------------------------------------------------*/

//
// Simple linear-allocation memory stack.
// Items are allocated via PushBytes() or the specialized operator new()s.
// Items are freed en masse by using FMemMark to Pop() them.
//
#if UNDYING_MEM
class CORE_API FMemStack
{
public:
	FMemStack()
	{
		Base = 0;
		Current = 0;
		MaxCurrent = 0;
		Top = 0;
	}

	// Get bytes.
	BYTE* PushBytes( INT AllocSize, INT _Align )
	{
		// Debug checks.
		guardSlow(FMemStack::PushBytes);

		#if __PSX2_EE__
		_Align = Max(_Align,16);
		#endif

		checkSlow(AllocSize>=0);
		checkSlow((_Align&(_Align-1))==0);
		checkSlow(Current<=MaxCurrent);

		PTRINT Align = (PTRINT) _Align;

		// Try to get memory from the current chunk.
		BYTE* Result = (BYTE *)(((PTRINT)Current+(Align-1))&~(Align-1));
		Current = Result + AllocSize;

		// Make sure we didn't overflow.
		if( Current > MaxCurrent )
		{
			MaxSizes += Base - MaxCurrent;
			MaxCurrent = Current;
			MaxSizes += Current - Base;
		}

		return Current < Top ? Result : NULL;
		unguardSlow;
	}

	// Main functions.
	void Init(BYTE* Memory, INT MemorySize)
	{
		guardSlow(FMemStack::Init);

		Base = Memory;
		Current = Memory;
		MaxCurrent = Memory;
		Top = &Memory[MemorySize];
		TotalSizes += MemorySize;

		unguardSlow;
	}
	void Exit()
	{
		guard(FMemStack::Exit);
		Tick();
		unguard;
	}
	void Tick()
	{
		guard(FMemStack::Tick);
		Current = Base;
		unguard;
	}
	void SetCurrent(BYTE* NewCurrent)
	{
		Current = NewCurrent;
	}
	void Reset()
	{
		check(Base);
		check(Current);
		check(MaxCurrent);
		check(Top);

		Current = Base;
	}
	INT GetByteCount() const
	{
		return Current - Base;
	}
	INT GetMaxByteCount() const
	{
		return MaxCurrent - Base;
	}
	BYTE* GetCurrent() const
	{
		return Current;
	}
	INT MaxBytesAvailable() const
	{
		return Top - Current;
	}

	// Friends.
	friend class FMemMark;
	friend void* operator new( size_t Size, FMemStack& Mem, INT Count=1, INT Align=DEFAULT_ALIGNMENT );
	friend void* operator new( size_t Size, FMemStack& Mem, EMemZeroed Tag, INT Count=1, INT Align=DEFAULT_ALIGNMENT );
	friend void* operator new( size_t Size, FMemStack& Mem, EMemOned Tag, INT Count=1, INT Align=DEFAULT_ALIGNMENT );
	friend void CORE_API ReportFMemStackAll( FOutputDevice* Out );

private:
	// Variables.
	BYTE* Base;
	BYTE* Current;
	BYTE* MaxCurrent;
	BYTE* Top;

	// Static.
	static INT TotalSizes;
	static INT MaxSizes;
};
#else
class CORE_API FMemStack
{
public:
	// Get bytes.
	inline BYTE* PushBytes( INT AllocSize, INT _Align )
	{
		// Debug checks.
		guardSlow(FMemStack::PushBytes);

		#if BUILD_64
		_Align = Max(_Align,16);
		#endif

		checkSlow(AllocSize>=0);
		checkSlow((_Align&(_Align-1))==0);
		checkSlow(Top<=End);

		PTRINT Align = (PTRINT) _Align;

		// Try to get memory from the current chunk.
		BYTE* Result = (BYTE *)(((PTRINT)Top+(Align-1))&~(Align-1));
		Top = Result + AllocSize;

		// Make sure we didn't overflow.
		if( Top > End )
		{
			// We'd pass the end of the current chunk, so allocate a new one.
			AllocateNewChunk( AllocSize + Align );
			Result = (BYTE *)(((PTRINT)Top+(Align-1))&~(Align-1));
			Top    = Result + AllocSize;
		}
		return Result;
		unguardSlow;
	}

	// Main functions.
	void Init( INT DefaultChunkSize, const TCHAR* InTag );
	void Exit();
	void Tick();
	INT GetByteCount();

	// Friends.
	friend class FMemMark;
	friend void* operator new( size_t Size, FMemStack& Mem, INT Count=1, INT Align=DEFAULT_ALIGNMENT );
	friend void* operator new( size_t Size, FMemStack& Mem, EMemZeroed Tag, INT Count=1, INT Align=DEFAULT_ALIGNMENT );
	friend void* operator new( size_t Size, FMemStack& Mem, EMemOned Tag, INT Count=1, INT Align=DEFAULT_ALIGNMENT );

	// Types.
	struct FTaggedMemory
	{
		FTaggedMemory* Next;
		INT DataSize;
		BYTE Data[1];
	};

private:
	// Constants.
	enum {MAX_CHUNKS=1024};

	// Variables.
	BYTE*			Top;				// Top of current chunk (Top<=End).
	BYTE*			End;				// End of current chunk.
	INT				DefaultChunkSize;	// Maximum chunk size to allocate.
	FTaggedMemory*	TopChunk;			// Only chunks 0..ActiveChunks-1 are valid.
	const TCHAR*	Tag;				// For mem logging.

	// Static.
	static FTaggedMemory* UnusedChunks;

	// Functions.
	BYTE* AllocateNewChunk( INT MinSize );
	void FreeChunks( FTaggedMemory* NewTopChunk );
};
#endif

CORE_API void ReportFMemStack( FOutputDevice* Out, const TCHAR* Text, const FMemStack& Mem );
CORE_API void ReportFMemStackAll( FOutputDevice* Out );

/*-----------------------------------------------------------------------------
	FMemStack templates.
-----------------------------------------------------------------------------*/

// Operator new for typesafe memory stack allocation.
template <class T> inline T* New( FMemStack& Mem, INT Count=1, INT Align=DEFAULT_ALIGNMENT )
{
	guardSlow(FMemStack::New);
	return (T*)Mem.PushBytes( Count*sizeof(T), Align );
	unguardSlow;
}
template <class T> inline T* NewZeroed( FMemStack& Mem, INT Count=1, INT Align=DEFAULT_ALIGNMENT )
{
	guardSlow(FMemStack::New);
	BYTE* Result = Mem.PushBytes( Count*sizeof(T), Align );
	appMemzero( Result, Count*sizeof(T) );
	return (T*)Result;
	unguardSlow;
}
template <class T> inline T* NewOned( FMemStack& Mem, INT Count=1, INT Align=DEFAULT_ALIGNMENT )
{
	guardSlow(FMemStack::New);
	return (T*)Mem.PushBytes( Count*sizeof(T), Align );
	//appMemset( Result, 0xff, Count*sizeof(T) );
	//return (T*)Result;
	unguardSlow;
}

/*-----------------------------------------------------------------------------
	FMemStack operator new's.
-----------------------------------------------------------------------------*/

// Operator new for typesafe memory stack allocation.
inline void* operator new( size_t Size, FMemStack& Mem, INT Count, INT Align )
{
	// Get uninitialized memory.
	guardSlow(FMemStack::New1);
	return Mem.PushBytes( (INT)Size*Count, Align );
	unguardSlow;
}
inline void* operator new( size_t Size, FMemStack& Mem, EMemZeroed Tag, INT Count, INT Align )
{
	// Get zero-filled memory.
	guardSlow(FMemStack::New2);
	BYTE* Result = Mem.PushBytes( (INT)Size*Count, Align );
	appMemzero( Result, (INT)Size*Count );
	return Result;
	unguardSlow;
}
inline void* operator new( size_t Size, FMemStack& Mem, EMemOned Tag, INT Count, INT Align )
{
	// Get one-filled memory.
	guardSlow(FMemStack::New3);
	BYTE* Result = Mem.PushBytes( (INT)Size*Count, Align );
	appMemset( Result, 0xff, (INT)Size*Count );
	return Result;
	unguardSlow;
}

/*-----------------------------------------------------------------------------
	FMemMark.
-----------------------------------------------------------------------------*/

//
// FMemMark marks a top-of-stack position in the memory stack.
// When the marker is constructed or initialized with a particular memory 
// stack, it saves the stack's current position. When marker is popped, it
// pops all items that were added to the stack subsequent to initialization.
//
#if UNDYING_MEM
class CORE_API FMemMark
{
public:
	// Constructors.
	FMemMark()
	{}
	FMemMark( FMemStack& InMem )
	{
		guardSlow(FMemMark::FMemMark);
		Mem          = &InMem;
		Top          = Mem->Current;
		unguardSlow;
	}

	// FMemMark interface.
	void Pop()
	{
		// Check state.
		guardSlow(FMemMark::Pop);

		// Restore the memory stack's state.
		if (Mem)
			Mem->Current = Top;
		unguardSlow;
	}

private:
	// Implementation variables.
	BYTE* Top;
	FMemStack* Mem;
};
#else
class CORE_API FMemMark
{
public:
	// Constructors.
	FMemMark()
	{}
	FMemMark( FMemStack& InMem )
	{
		guardSlow(FMemMark::FMemMark);
		Mem          = &InMem;
		Top          = Mem->Top;
		SavedChunk   = Mem->TopChunk;
		unguardSlow;
	}

	// FMemMark interface.
	void Pop()
	{
		// Check state.
		guardSlow(FMemMark::Pop);

		// Unlock any new chunks that were allocated.
		if( SavedChunk != Mem->TopChunk )
			Mem->FreeChunks( SavedChunk );

		// Restore the memory stack's state.
		Mem->Top = Top;
		unguardSlow;
	}

private:
	// Implementation variables.
	FMemStack* Mem;
	BYTE* Top;
	FMemStack::FTaggedMemory* SavedChunk;
};
#endif

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
