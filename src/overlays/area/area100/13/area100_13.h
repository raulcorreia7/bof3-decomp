#ifndef OVERLAY_WORLD02_AREA100_13_H
#define OVERLAY_WORLD02_AREA100_13_H

/* The world02/area100/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern Callback D_801F407C[];
/* D_801F4084 */
extern Callback g_AreaModeHandlers[];
extern u16      D_801F4F5C[];
extern Callback D_801F4F68[];

/* func_801F31E8 */
void Area_WyndiaBasementBeamDraw(Vec3S32* pos, s32 height);

void Area_DrawActorLightPillar_801F2D18(void);
s32  Area_WyndiaBasementBeamStart(void);
void Area_ActorSnapToGround(void);
void Area_DrawActorLightPillar(void);

extern u8  D_801F4090[];
extern u8* D_801F4360[];
extern u8  D_801F4394[];
extern u8* D_801F4790[];
extern u8  D_801F47E0[];
extern u8* D_801F4850[];
extern u8  D_801F485C[];
#endif
