
// FFileManagerArc

#include "FFileManagerGeneric.h"

class FArchiveBufferReader : public FArchiveFileReaderGeneric
{
public:
	FArchiveBufferReader(const TArray<BYTE>& InBytes)
		: Bytes( InBytes ), FArchiveFileReaderGeneric(TEXT("Buffer"), GError, InBytes.Num(), 4096)
	{
		// FArchiveFileReader* Reader = new(TEXT("WindowsFileReader"))FArchiveFileReader(Filename,Error,GetFileSize(Handle,NULL),4096);

	}
	INT Read( void* V, INT Length, INT InPos)
	{
		Seek(InPos);
		Serialize(V, Length);
		return Length;
	}
	void FileSeek(INT InPos)
	{
		
	}
	INT FileRead(void* V, INT Length)
	{
		return 0;
	}

	const TArray<BYTE>& Bytes;
};

class FArchiveBufferWriter : public FArchiveFileWriterGeneric
{
public:
	FArchiveBufferWriter(FOutputDevice* InError, INT InPos, INT InSize)
		: FArchiveFileWriterGeneric(InError, InPos, InSize)
	{
	}
	void Seek( INT InPos )
	{
		if( bCompressed && InPos > InitialCompPos )
		{
			ArIsError = 1;
			Error->Logf( LocalizeError("SeekFailed",TEXT("Core")) );
			return;
		}

		Flush();
		//if( SetFilePointer( File, InPos, 0, FILE_BEGIN )==0xFFFFFFFF )
		//{
		//	ArIsError = 1;
		//	Error->Logf( LocalizeError("SeekFailed",TEXT("Core")) );
		//}
		Pos = InPos;
	}
	void Write(void* V, INT Length)
	{
		Serialize( V, Length );
	}
};