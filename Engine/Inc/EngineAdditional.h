// Structures.

struct FSoundProps
{
    FLOAT Volume;
    FLOAT Pitch;
    FLOAT Radius;
    FLOAT PitchDelta;
    FLOAT VolumeDelta;
};

// Holds all the specific info related to damage
struct FDamageInfo
{
    FLOAT 	Damage;				                // Damage Amount (Hitpoints)
    INT 	ManaCost;			                // Damage Amount (Hitpoints)
    FName	DamageType;			                // Damage Type
    FStringNoInit	DamageString;		        // Damage String - used to construc messages
    BITFIELD bMagical:1 GCC_PACK(4);            // Damage is magical
    AActor* Deliverer GCC_PACK(4);			    // Actor Delivering this damage
    BITFIELD bBounceProjectile:1 GCC_PACK(4);   // A projectile delivering this damage needs to be destroyed
    FLOAT	EffectStrength GCC_PACK(4);		    // Strength of the secondary effects of being damage
    FName	JointName;			                // Name of the joint to apply damage to
    FVector	ImpactForce;		                // direction and magnatude of the damage impact on the skeleton
    FLOAT	DamageMultiplier;	                // damage multiplier - for head shots.
    FLOAT	DamageRadius;		                // radius of area effect (explosive) damage.
    FVector	DamageLocation;		                // location of area effect (explosive) damage.
};

struct FStatInfo
{
    BITFIELD bEnabled:1 GCC_PACK(4);
    UTexture* Icon GCC_PACK(4);
    FColor	Color;	

    FStringNoInit TechInfo[7];
    FStringNoInit Title;

    FLOAT	Shame;
    FLOAT	PeakShame;

    FLOAT	DisplayTime;

    FLOAT	Max;
    FLOAT	DisplayMax;

    INT     DataType; // EStatDataType

    class UStatData* Data;
};

struct FSubtitleInfo
{
    FLOAT Timer;
    FStringNoInit Name;
    FStringNoInit Text[10];
    INT Number;
    INT X, Y;
};

// General SoundSet struct
struct FSoundSet
{
    USound* Sound;

    FLOAT Pitch;
    FLOAT PitchVar;
    FLOAT Volume;
    FLOAT VolumeVar;
};

struct FCreatureSoundGroup
{
	USound*		    Sounds[10];

	INT			    NumSounds;
	INT             Slot; // ESoundSlot

	FLOAT		    Pitch;
	FLOAT		    PitchVar;
	FLOAT		    Volume;
	FLOAT		    VolumeVar;
	FLOAT		    Radius;
};


// Footstep Matrix stuff
struct FFootStepSoundProperties
{
    USound* Sound1;
    USound* Sound2;
    USound* Sound3;
    USound* Sound4;

    FLOAT Pitch;
    FLOAT PitchVar;
    FLOAT Volume;
    FLOAT VolumeVar;
};

struct FFootSoundEntry
{
    FFootStepSoundProperties	FootStep;
    FSoundSet					Land;
    FSoundSet					Scuff;
};

// struct used for each actuator
struct FActData
{
    FLOAT timer;
    FLOAT stamp;
    INT directdata;
    INT func;
    INT subfunc;
    INT directdatasize;
    INT	effect;
};

struct FImpactSoundParams
{
    FLOAT MaxVolume;
    FLOAT MinVolume;
    FLOAT Radius;
    FLOAT MaxPitch;
    FLOAT MinPitch;
    USound* Sound_1;
    USound* Sound_2;
    USound* Sound_3;
};

// Impact Matrix stuff
struct FImpactSoundProperties
{
    FLOAT	O_Volume;
    FLOAT	O_VolumeVar;
    FLOAT	O_Pitch;
    FLOAT	O_PitchVar;

    USound*	Sound1;
    USound*	Sound2;
    USound*	Sound3;

    FLOAT	T_Volume;
    FLOAT	T_VolumeVar;
    FLOAT	T_Pitch;
    FLOAT	T_PitchVar;
};

struct FImpactSoundEntry
{
    FImpactSoundProperties Impact;
    FSoundSet Slide;
};
