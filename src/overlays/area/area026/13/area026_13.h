#ifndef OVERLAY_WORLD00_AREA026_13_H
#define OVERLAY_WORLD00_AREA026_13_H

#include "area/map.h"

/* The area026 world overlay's local declarations: the 0x40-byte world work
 * record, its handler table and prototypes. Only this image includes the
 * file. */

#include "overlays/area/worlds/world00.h"

extern u8 D_801F341C[6336];
extern u8 D_801F4CE4;

void Area_AddCameraOffsetY20(void);
void Area_AnswerPickMessageScript(void);
void Area_ClearFlag40(void);
void Area_ClearFlag41(void);
void Area_ClearFlag43(void);
void Area_ClearFlag44(void);
void Area_GiveEgg(void);
void Area_SetFlag40(void);
void Area_SetFlag41ClearFlag40(void);
void Area_SetFlag43(void);
void Area_SetFlag44(void);
void Area_SetFlag46(void);
void Area_SubCameraOffsetY20(void);
void UI_MessageAnswerSelectValue(void);
void func_801F3280(void);
void func_801F32B8(void);
void func_801F3360(void);

#endif
