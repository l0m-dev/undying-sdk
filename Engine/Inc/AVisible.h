/*=============================================================================
	AVisible.h.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.
=============================================================================*/

	// Constructors.
	AVisible() {}

	// UObject interface.
	virtual INT* GetOptimizedRepList( BYTE* InDefault, FPropertyRetirement* Retire, INT* Ptr, UPackageMap* Map );
	void Serialize( FArchive& Ar )
	{
		guard(AVisible::Serialize);
		Super::Serialize( Ar );

		if (Ar.IsLoading() && Ar.Ver() < 72)
		{
			SoundRadius = appSqrt(SoundRadius) * 5.0;
		}
		unguard;
	}

	// Physics functions.
	void physicsRotation(FLOAT deltaTime);

	// Sound functions.
	void PlayImpactSound(INT Slot, UTexture* HitTexture, BYTE ImpactType, FVector Location, FLOAT Volume, FLOAT Radius, FLOAT Pitch);

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
