#ifndef PLATFORM_CONFIG_H
#define PLATFORM_CONFIG_H

/*
 * Orthogonal build axes:
 *   TARGET_PSX   1 = PS1 MIPS hardware/ABI (32-bit pointers, PSX_ADDR identity, g_Self in scratchpad RAM)
 *                0 = host C ABI (Desktop/Mobile/WASM; PSX_ADDR arena map, g_ScratchPad.self)
 *   MATCHING     1 = GCC 2.7.2 retail byte-match hacks active (FAKE_*, USE_ASM match units)
 *                0 = portable C for nonmatching PS1 builds (TARGET_PSX=1) or host builds (TARGET_PSX=0)
 *   USE_ASM      1 = link hand-written MIPS assembly (TARGET_PSX && MATCHING)
 *                0 = compile C models
 *   AVOID_UB     1 = enable retail-UB guards (defaults on whenever !MATCHING)
 *
 * Legacy -DMATCHING / -DMATCHING=1 / -DMATCHING=0 and -DNON_MATCHING flags remain supported.
 */
#ifndef TARGET_PSX
  #if defined(MATCHING) && MATCHING
    #define TARGET_PSX 1
  #else
    #define TARGET_PSX 0
  #endif
#endif

/* Layout probes use the PS1 ABI without enabling matching assembly. */
#ifndef PSX_ABI
  #define PSX_ABI TARGET_PSX
#endif

#ifndef DECOMP_FEATURE_WIDESCREEN
  #define DECOMP_FEATURE_WIDESCREEN 0
#endif

/* Host GPU links use offsets into the resident data table. Keep that layout
 * identical in both builds so a link following these arrays has one address. */
#if PSX_ABI
  #define DECOMP_CELL_STORAGE             0x400
  #define DECOMP_PANEL_SORT_ITEM_CAPACITY 100
  #define DECOMP_PANEL_SORT_INDEX_TYPE    s8
  #define DECOMP_AREA_DRAW_ACTOR_CAPACITY 30
  #define DECOMP_AREA_GRID_ACTOR_CAPACITY 40
#else
  #ifndef DECOMP_CELL_STORAGE
    #define DECOMP_CELL_STORAGE 0x1000
  #endif
  #ifndef DECOMP_PANEL_SORT_ITEM_CAPACITY
    #define DECOMP_PANEL_SORT_ITEM_CAPACITY 256
  #endif
  #define DECOMP_PANEL_SORT_INDEX_TYPE s32
  #ifndef DECOMP_AREA_DRAW_ACTOR_CAPACITY
    #define DECOMP_AREA_DRAW_ACTOR_CAPACITY 64
  #endif
  #ifndef DECOMP_AREA_GRID_ACTOR_CAPACITY
    #define DECOMP_AREA_GRID_ACTOR_CAPACITY 128
  #endif
#endif

#if DECOMP_FEATURE_WIDESCREEN
  /* A visible cell can also need two walls. Keep slot zero reserved, use a power
 * of two for the free ring and leave the top four bits of prim_slot for flags. */
  #define VIEWPORT_CELL_CAPACITY DECOMP_CELL_STORAGE
#else
  #define VIEWPORT_CELL_CAPACITY 0x400
#endif

#ifndef MATCHING
  #if defined(NON_MATCHING)
    #define MATCHING 0
  #else
    #define MATCHING TARGET_PSX
  #endif
#endif

/* A native target may supply its own declarations for the platform interface. */
#if PSX_ABI || MATCHING
  #ifdef PLATFORM_SDK_HEADER
    #error "A native platform provider cannot replace the PS1 SDK"
  #endif
#elif !defined(PLATFORM_SDK_HEADER)
  #define PLATFORM_SDK_HEADER "platform/native/sdk.h"
#endif

/* 1 where hand-written MIPS assembly links directly; 0 where the C model builds. */
#ifndef USE_ASM
  #if TARGET_PSX && MATCHING
    #define USE_ASM 1
  #else
    #define USE_ASM 0
  #endif
#endif

/* Enable retail-UB guards automatically outside the retail byte-matching build. */
#if !MATCHING && !defined(AVOID_UB)
  #define AVOID_UB 1
#endif

#endif
