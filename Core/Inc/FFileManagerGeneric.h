/*=============================================================================
	FFileManagerGeneric.h: Unreal generic file manager support code.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.

	This base class simplifies FFileManager implementations by providing
	simple, unoptimized implementations of functions whose implementations
	can be derived from other functions.

	Revision history:
		* Created by Tim Sweeney
=============================================================================*/

/*-----------------------------------------------------------------------------
	File Manager.
-----------------------------------------------------------------------------*/

#include <sys/types.h>
#include <sys/stat.h>

class CORE_API FFileManagerGeneric : public FFileManager
{
public:
	INT FileSize( const TCHAR* Filename );
	UBOOL Copy( const TCHAR* DestFile, const TCHAR* SrcFile, UBOOL ReplaceExisting, UBOOL EvenIfReadOnly, UBOOL Attributes, void (*Progress)(FLOAT Fraction) );
	UBOOL MakeDirectory( const TCHAR* Path, UBOOL Tree=0 );
	UBOOL DeleteDirectory( const TCHAR* Path, UBOOL RequireExists=0, UBOOL Tree=0 );
	UBOOL Move( const TCHAR* Dest, const TCHAR* Src, UBOOL ReplaceExisting=1, UBOOL EvenIfReadOnly=0, UBOOL Attributes=0 );
	SQWORD GetGlobalTime( const TCHAR* Filename );
	UBOOL SetGlobalTime( const TCHAR* Filename );
private:
	UBOOL IsDrive( const TCHAR* Path );
};

struct FZTag
{
	INT MagicNumber;
	INT CompressedSize;
	INT UncompressedSize;
};

// File reader.
class CORE_API FArchiveFileReaderGeneric : public FArchive
{
public:
	FArchiveFileReaderGeneric(const TCHAR* InName, FOutputDevice* InError, INT InSize, INT InCount);
	~FArchiveFileReaderGeneric();
	virtual void FileSeek(INT InPos) = 0;
	virtual INT FileRead(void* V, INT Length) = 0;
	INT Tell()
	{
		return Pos;
	}
	INT TotalSize()
	{
		return Size;
	}
	INT Read( void* V, INT Length, INT InPos);
	void DecompressBlock(FZTag* Tag, INT InPos);
	void _Precache(INT HintCount);
	void Precache(INT HintCount);
	void Seek(INT InPos);
	void SetCompressed();
	void Serialize(void* V, INT Length);
	FOutputDevice* Error;
	INT Size;
	INT Pos;
	bool Sem;
	bool bCompressed;
	INT InitialCompPos;
	INT BufferBase;
	INT BufferCount;
	INT BufferSize;
	BYTE* Buffer;
	INT CompressedSize;
	BYTE* CompressedBuffer;
	TArray<FZTag> Tags;
	FString FileName;
	int Unknown[12];
	HANDLE File;
};

class CORE_API FArchiveFileWriterGeneric : public FArchive
{
public:
	FArchiveFileWriterGeneric( FOutputDevice* InError, INT InPos, INT InSize );
	~FArchiveFileWriterGeneric();
	virtual void Write(void* V, INT Length) = 0;
	INT Tell()
	{
		return Pos;
	}
	void SetCompressed();
	void Serialize( void* V, INT Length );
	void Flush();
	FOutputDevice* Error;
	INT Pos;
	bool bCompressed;
	INT InitialCompPos;
	INT BufferCount;
	INT BufferSize;
	BYTE* Buffer;
	INT CompressedSize;
	BYTE* CompressedBuffer;
	HANDLE File;
};


/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
