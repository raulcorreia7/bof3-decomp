#ifndef OVERLAY_WORLD03_AREA132_13_H
#define OVERLAY_WORLD03_AREA132_13_H

/* The world03/area132/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* D_801F3DD8 */
extern GuestCallback g_AreaModeHandlers[];
extern GuestCallback D_801F3DE4[];
extern GuestCallback D_801F3DF8[];
extern GuestCallback D_801F3E00[];
extern u8*           D_801F4A88;

/* The spawn slot's draw and step; the update passes the slot it advances. */
void func_801F3560(AreaSpawnSlot* slot);

/* func_801F3800 */
u8* Area_FindFreeEffectRow(void);

void Area_DoNothing(void);
void Area_RunStep(void);
void Area_SpawnPeriodicEffect(void);
void func_801F2E88(void);
void func_801F2F20(void);

void Area_ZubloRingStart(void);
void Area_ZubloRingGrow(void);
void Area_ZubloRingFade(void);
void Area_PickAnimByDirection(void);
void Area_SpawnType73(void);
void Area_SpawnType73Pair(void);
void Area_SpawnType74(void);
void Area_JunkBoatDisableSceneMode(void);

#endif
