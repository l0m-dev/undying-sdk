/*=============================================================================
	UStatData.h: Stat Data.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.
=============================================================================*/

class ENGINE_API UStatData : public UObject
{
	DECLARE_CLASS(UStatData,UObject,0,Engine)
	NO_DEFAULT_CONSTRUCTOR(UStatData)
};

class ENGINE_API UMeshData : public UObject
{
	DECLARE_CLASS(UMeshData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UMeshData)
};

class ENGINE_API UParticleData : public UObject
{
	DECLARE_CLASS(UParticleData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UParticleData)
};

class ENGINE_API UAnimationData : public UObject
{
	DECLARE_CLASS(UAnimationData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UAnimationData)
};

class ENGINE_API UScriptData : public UObject
{
	DECLARE_CLASS(UScriptData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UScriptData)
};

class ENGINE_API UPhysicsData : public UObject
{
	DECLARE_CLASS(UPhysicsData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UPhysicsData)
};

class ENGINE_API URenderData : public UObject
{
	DECLARE_CLASS(URenderData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(URenderData)
};

class ENGINE_API UShadowData : public UObject
{
	DECLARE_CLASS(UShadowData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UShadowData)
};

class ENGINE_API UBSPData : public UObject
{
	DECLARE_CLASS(UBSPData,UObject,0,Engine);
	NO_DEFAULT_CONSTRUCTOR(UBSPData)
};

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
