#ifndef OVERLAY_SCENARIO_SCENA11_00_H
#define OVERLAY_SCENARIO_SCENA11_00_H

/* The scenario/scena11/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

extern u8       D_80145F09;
extern u8       D_80145FA8;
extern s16      D_801492DA;
extern u32      D_801F6C00;
/* D_801FAEC0 */
extern Callback g_SceneEntityKindHandlers[];
/* D_801FAF24 */

extern u8       D_801FAECC[];
/* D_801FAEF0 */
extern Callback g_SceneFrameRoutines[];
/* D_801FAEFC */
extern Callback g_SceneStateRoutines[];
extern u16      g_AreaCameraOffsetZHalf;

extern Vec3S32 D_801481E8;
extern Vec3S32 D_801481F8;

#endif
