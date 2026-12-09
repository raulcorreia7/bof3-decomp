#ifndef OVERLAY_WORLD02_AREA100_13_H
#define OVERLAY_WORLD02_AREA100_13_H

/* The world02/area100/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern GuestCallback D_801F407C[];
/* D_801F4084 */
extern GuestCallback g_AreaModeHandlers[];
extern u16           D_801F4F5C[];
extern GuestCallback D_801F4F68[];

void Area_ActorSnapToGround(void);
void Area_DrawActorLightPillar(void);

extern u8  D_801F4090[];
extern u8* D_801F4360[];
extern u8  D_801F4394[];
extern u8* D_801F4790[];
extern u8  D_801F47E0[];
extern u8* D_801F4850[];
extern u8  D_801F485C[];
s32        Area_WyndiaBasementStepTrigger(s32 x, s32 y);

void Area_WyndiaBasementInitCells(void);

#endif
