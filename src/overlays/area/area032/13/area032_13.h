#ifndef OVERLAY_WORLD00_AREA032_13_H
#define OVERLAY_WORLD00_AREA032_13_H

/* The area032 world overlay's local declarations: the sprite and scratch views,
 * its handler table and prototypes. Only this image includes the file. */
#include "overlays/area/worlds/world00.h"

extern u8       D_801468E4[];
/* D_801F3F80 */
extern Callback g_AreaModeHandlers[];

void func_801F2DAC(void);
/* func_801F2E64 */
void Area_ShrinkDisc(void);
/* func_801F2EE4 */
/* func_801F30A8 */
void Area_RunMode(void);
void func_801F30EC(void);
/* func_801F35B4 */
void func_801F363C(void);
/* func_801F36A0 */
void UI_MessageClear(void);
/* func_801F36E4 */
void Area_RunSubStep(void);
void func_801F3728(void);
void func_801F378C(void);
/* func_801F3800 */
void Area_RunSubStep_801F3800(void);
void func_801F3844(void);
void func_801F3920(void);
void func_801F3C18(void);
/* func_801F2EE4 */
void Area_ClearActor(void);

#endif
