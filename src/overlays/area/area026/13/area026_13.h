#ifndef OVERLAY_WORLD00_AREA026_13_H
#define OVERLAY_WORLD00_AREA026_13_H

/* The area026 world overlay's local declarations: the 0x40-byte world work
 * record, its handler table and prototypes. Only this image includes the
 * file. */

#include "overlays/area/worlds/world00.h"

extern u8 D_801F341C[6336];
extern u8 D_801F4CE4;

/* func_801F2C94 */
void Area_TurnSpinEffect(void);
void func_801F2D5C(s32* center, s32 radius);
void func_801F2E04(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y);
/* func_801F300C */
void Area_AnswerPickMessageScript(void);
/* func_801F30D4 */
void Area_ClearFlag41(void);
/* func_801F30FC */
void Area_SetFlag40(void);
/* func_801F3124 */
void Area_ClearFlag40(void);
/* func_801F3174 */
void Area_ClearFlag43(void);
/* func_801F319C */
void Area_SetFlag44(void);
/* func_801F31C4 */
void Area_ClearFlag44(void);
void func_801F3280(void);
void func_801F32B8(void);
/* func_801F3338 */
void Area_SetFlag46(void);
/* func_801F2D1C */
void Area_ClearActor(void);
/* func_801F2D3C */
void Area_ClearActor_801F2D3C(void);

#endif
