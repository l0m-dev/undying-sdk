/*=============================================================================
	AParticleFX.h.
	Copyright 1999 DreamWorks Interactive. All Rights Reserved.
=============================================================================*/

	// Constructors.
	AParticleFX();

	// UObject interface.
	virtual void Destroy();
	virtual void InitExecution();
	virtual void PostEditChange();

	// AActor interface.
	virtual UParticleList* GetParticleList();
	UBOOL Tick( FLOAT DeltaTime, enum ELevelTick TickType );

	// ParticleFX interface.
	virtual void CreateParticleList();
	virtual int EmitParticles(FLOAT Tick = 0.0f);
	virtual void UpdateParticles(FLOAT Tick = 0.0f);
	virtual void GetParams(FParams& Params);
	virtual bool AddParticle( int Id,  FVector& Position, FParams* Params );
	virtual int RecomputeDeltas(INT Id);

	virtual bool Update(FLOAT Tick = 0.0f);
	FLOAT MaxLifetime();

	FLOAT Lod( float ScreenFrac );
	FLOAT LodParticles( float ScreenFrac );
	FLOAT LodParticleDensity( struct FSceneNode* Frame, float ScreenFrac );
	static FLOAT	ParticleLOD;

