#ifndef OVERLAY_WORLD04_AREA172_13_H
#define OVERLAY_WORLD04_AREA172_13_H

/* The world04/area172/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "area/effects.h"

#define AREA_SPIN_RADIUS     24
#define AREA_SPIN_PITCH      (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK 0x3
#define AREA_SPIN_SCALE_BASE 4
#define AREA_SPIN_FADE       0

/* The scratchpad cell holding this mode's work pointer. */

/* The payload's first words: the per-state handler pointers. */
extern u8 D_801F507C[];
extern s8 D_801F6780[];

/* The overlay's flag word. */

/* func_801F2DF4 */
void Area_TeepoDrawScreenTint(s32 blend_mode);
/* func_801F4060 */
void Area_TeepoDrawFlash(s16 level);
/* func_801F4138 */
void Area_TeepoDrawBurst(s16 x, s16 y, s16 radius, s16 color0, s16 color1);
void func_801F47F0(void);
/* func_801F4E8C */
void Area_TeepoFightDrawPanel(s16 x, s16 y);

#define AREA_SPAWN_SLOT_LIFE        0x20
#define AREA_SPAWN_SLOT_RADIUS      0x180
#define AREA_SPAWN_SLOT_CORE_SHADE  SELF(Actor)->tint.bytes.rgb.r
#define AREA_SPAWN_SLOT_RADIUS_STEP 0xC

/* func_801F36C0 */
void Area_TeepoDrawRing(void* position, s32 radius, s32 colors);
/* func_801F3BFC */
void Area_TeepoDrawDebrisPiece(const SpinEffect* spin);
/* func_801F3FAC */
void Area_TeepoDrawDebris(void);

/* func_801F4F70 */
void Area_TeepoDrawShade(s32 x, s32 y);

#endif
