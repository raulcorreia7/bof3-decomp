#ifndef OVERLAY_WORLD03_AREA132_13_H
#define OVERLAY_WORLD03_AREA132_13_H

/* The world03/area132/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "sys/actor.h"
#include "overlays/area/worlds/world03.h"

/* g_AreaModeRoutines */
/* D_801F3DD8 */
extern u8       g_AreaModeRoutines[];
/* D_801F3DE4 */
extern Callback g_AreaMode2Routines[];
/* D_801F3DEC */
extern Callback g_AreaStepRoutines[];
extern Callback D_801F3DF8[];
/* D_801F3E00 */
extern Callback g_AreaMode3Routines[];
extern u8*      D_801F4A88;

/* The spawn slot's draw and step; the update passes the slot it advances. */
void func_801F3560(AreaSpawnSlot* slot);

void func_801F37A4(u8* effect);
/* func_801F3800 */
u8*  Area_FindFreeEffectRow(void);
u8   func_801F38B0(void);

void func_801F3268(void);

#endif
