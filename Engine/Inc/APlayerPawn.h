/*=============================================================================
	APlayerPawn.h: A player pawn.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.
=============================================================================*/

	// Constructors.
	APlayerPawn() {}

	// AActor interface.
	INT* GetOptimizedRepList( BYTE* InDefault, FPropertyRetirement* Retire, INT* Ptr, UPackageMap* Map );
	void AdjustScale();

	// APlayerPawn interface.
	void SetPlayer( UPlayer* Player );

	// PlayerPawn Render Control Interface (RCI).
	// Override the operations in the game-specific PlayerPawn class to control rendering
	virtual bool ClearScreen();
	virtual bool RecomputeLighting();
	virtual bool CanSee( const AActor* Actor );
	virtual INT GetViewZone( INT iViewZone, const UModel* Model );
	virtual bool IsZoneVisible( INT iZone );
	virtual bool IsActorVisible( const AActor* Actor );
	virtual FLOAT ScryeFraction( const AActor* Actor );
	virtual FLOAT ScryeOpacity( const AActor* Actor );

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
