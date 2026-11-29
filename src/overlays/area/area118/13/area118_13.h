#ifndef OVERLAY_WORLD03_AREA118_13_H
#define OVERLAY_WORLD03_AREA118_13_H

/* The world03/area118/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "sys/actor.h"
#include "overlays/area/worlds/world03.h"

extern u8  D_80144ED0[];
extern u8  D_801F511C[];
extern u8  D_801F5138[];
extern u16 D_801F513C[];
extern u16 D_801F514C[];
extern u8  D_801F515C[];
extern u8  D_801F515D[];
extern u8  D_801F5198[];
/* The cell coordinate byte pairs and the half distances of the slots the seed
 * step indexes: the pair at D_801F51B0[slot * 2], the half distance at D_801F51B4[slot]. */
extern u8  D_801F51B0[];
extern u8  D_801F51B1[];
extern u16 D_801F51B4[];
extern u8  D_801F5994[];
extern u8  D_801F5998[];
extern u8  D_801F5999[];
extern u8  D_801F59E0[];
extern u8  D_801F59E1[];
extern u8  D_801F59E2[];
extern u8  D_801F59E3[];
extern u16 D_801F59E4;
extern u8  D_801F59E8;
extern u8  D_801F59EC;

/* func_801F33A4 */
void Area_FactoryGateWait(void);
/* func_801F381C */
void Area_FactoryDrawGate(s32 sample_height);
/* func_801F4278 */
void Area_FactoryWallShine(void);
/* func_801F43FC */
void Area_FactoryWallWaitSet(void);
/* func_801F4634 */
void Area_FactoryDrawWall(s32, s32);
/* func_801F48E0 */
void Area_FactoryDrawWallLine(void);
/* The work bound lookup of the party row's trigger box. */
u8   func_801F4C08(u8 member);
void func_801F4CD0(void);
/* The resident field-step helpers the party sync calls. */

#endif
