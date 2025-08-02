class CORE_API UMemoryCard : public UObject
{
public:
	FArchive* GetArchive()
	{
		return NULL;
	}

	// Minimum size of a save game.  This should include icon sizes.
	static const INT MemoryCardGameSizeOverhead;

	DECLARE_FUNCTION(QuerySlot);
	DECLARE_FUNCTION(IsFormated);
	DECLARE_FUNCTION(Format);
	DECLARE_FUNCTION(UnFormat);
	DECLARE_FUNCTION(GetNumSaveGames);
	DECLARE_FUNCTION(RewindSaveGameList);
	DECLARE_FUNCTION(GetNextSaveGame);
	DECLARE_FUNCTION(DeleteSaveGame);
	DECLARE_FUNCTION(CreateNewSaveGame);
	DECLARE_FUNCTION(OpenSaveGame);
	DECLARE_FUNCTION(CloseSaveGame);
	DECLARE_FUNCTION(GetAvailableMemory);
	DECLARE_FUNCTION(DeleteOtherSaveGames);
	DECLARE_FUNCTION(GetOtherGamesSize);
	DECLARE_CLASS(UMemoryCard,UObject,CLASS_Transient,Core)
};