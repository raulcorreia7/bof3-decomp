#ifndef OVERLAY_CAMERA_H
#define OVERLAY_CAMERA_H

#include "types.h"
#include "psx/psyq.h"
extern void Camera_Update(void);
void        Camera_ApplyMatrix(void* matrix);
u8          Camera_StepX(s16 target, s8 step);
u8          Camera_StepY(s16 target, s8 step);
u8          Camera_StepZ(s16 target, s8 step);
bool        Camera_StepAngle(s16 degrees, s8 duration);

void* Camera_SetMatrix(void* out_matrix);
void  Camera_ProjectPoint(s32* pos, DVECTOR* screen_xy);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_CAMERA_H_LOCAL)
#define OVERLAY_CAMERA_H_LOCAL

void Camera_PanAngleRun(void);
void Camera_PanAngleStart(void);
void Camera_PanAngleStep(void);
void Camera_PanAngleEnd(void);
void Camera_PanZoomRun(void);
void Camera_PanZoomStart(void);
void Camera_PanZoomStep(void);
void Camera_PanZoomEnd(void);
void Camera_SetEncounter(s32 mode);

s32 Camera_TurnX(s16 target_degrees, s8 step_degrees);
s32 Camera_TurnZ(s16 target_degrees, s8 step_degrees);

#endif
