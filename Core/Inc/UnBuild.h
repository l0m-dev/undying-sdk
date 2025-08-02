/*=============================================================================
	UnBuild.h: Unreal build settings.
	Copyright 1997-1999 Epic Games, Inc. All Rights Reserved.
=============================================================================*/

#if defined(_DEBUG) && !defined(_REALLY_WANT_DEBUG)
#error "Your active configuration is set to DEBUG.  Click here for important information!"
//
// ** IMPORTANT INFORMATION **
//
// When running in DEBUG mode, all errors intentionally trigger a breakpoint. 
// Therefore, DEBUG  builds are only suitable for running from within the debugger.  
// If you run DEBUG builds outside the debugger, you will get a GPF when an error 
// occurs instead of a useful error message.  If this is what you want, 
// define _REALLY_WANT_DEBUG and recompile.
//
// This message is here because Visual C++ sets itself to DEBUG mode when you 
// first load Unreal.dsw, which is probably not what you want.
//
// Always do a full recompile of 100% of the C++ code (all DLL's and EXE's) 
// when switching between DEBUG and RELEASE builds.  The two builds generate 
// the same named EXE's and DLL's, but they are not compatible.
// 
#endif

/*-----------------------------------------------------------------------------
	Major build options.
-----------------------------------------------------------------------------*/

// Whether to turn off all checks.
#ifndef DO_CHECK
#define DO_CHECK 1
#endif

// Whether to track call-stack errors.
#ifndef DO_GUARD
#define DO_GUARD 1
#endif

// Whether to track call-stack errors in performance critical routines.
#ifndef DO_GUARD_SLOW
#define DO_GUARD_SLOW 0
#endif

// Whether to perform CPU-intensive timing of critical loops.
#ifndef DO_CLOCK_SLOW
#define DO_CLOCK_SLOW 0
#endif

// Whether to gather performance statistics.
#ifndef STATS
#define STATS 0 // todo: enable
#endif

// Whether to use Intel assembler code.
#ifndef ASM
#define ASM 1
#endif

// Whether to use 3DNow! assembler code.
#ifndef ASM3DNOW
#define ASM3DNOW 0
#endif

// Whether to use Katmai assembler code.
#ifndef ASMKNI
#define ASMKNI 0
#endif

// Demo version.
#ifndef DEMOVERSION
#define DEMOVERSION 0
#endif

#ifndef LEGEND
#define LEGEND 1
#endif

// General compatibility settings.
#if UNDYING_COMPAT
#define UNDYING_MEM 1
#define UNDYING_COMPAT_EXE 1
#endif

// Additions that don't break compatibility.
#define ADDITIONS_FIXES 1
#define ADDITIONS_IMPROVEMENTS 1

#if BUILD_64

// stijn: in 64-bit builds, we can always align everything at its natural
// boundaries
# define VECTOR_ALIGNMENT 16
# define OBJECT_ALIGNMENT 16 // needs to be >= VECTOR_ALIGNMENT
# define POINTER_ALIGNMENT 8

#elif defined(_MSC_VER)

// stijn: in the 32-bit Windows builds, we want to retain the 4-byte packing for
// binary compatibility with existing native mods
# define VECTOR_ALIGNMENT 4
# define OBJECT_ALIGNMENT 4
# define POINTER_ALIGNMENT 4

#else

// stijn: for all other targets, we can just align at natural boundaries
# define VECTOR_ALIGNMENT 16
# define OBJECT_ALIGNMENT 16
# define POINTER_ALIGNMENT 4

#endif

/*-----------------------------------------------------------------------------
	The End.
-----------------------------------------------------------------------------*/
