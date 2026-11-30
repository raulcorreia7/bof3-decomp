#ifndef OVERLAY_SCENARIO_SCENA17_00_H
#define OVERLAY_SCENARIO_SCENA17_00_H

/* The scenario/scena17/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

void            Shop_DispatchStep(void);
extern u8       D_80143BB4;
extern s8       D_80146873;
extern Callback D_801F973C[];
extern Callback D_801F9748[];

/* sig-kept: the callee masks semi to u8; an s32 parameter keeps GCC 2.7.2's prologue copy order. */
/* D_801F97DC */
extern u8       g_EndingGlyphWidth[];
/* D_801F981C */
extern u8*      g_EndingRollText[];
extern Callback D_801F9758[];

extern Callback D_801F9798[];

/* D_801F97A4 */
extern Callback g_SceneStateRoutines[];
/* D_801F97D8 */
/* D_801F9DBC */
extern Callback g_SceneSaveMenuRoutines[];
/* D_801F9DD0 */
extern u16      g_EndingRollLine;
/* D_801F9DD4 */
extern u8       g_EndingRollScroll;
extern u8       D_801F9DD8;

#endif
