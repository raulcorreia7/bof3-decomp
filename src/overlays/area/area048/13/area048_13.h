#ifndef OVERLAY_WORLD01_AREA048_13_H
#define OVERLAY_WORLD01_AREA048_13_H

/* The world01/area048/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

extern u8  D_8014686B;
/* The disc's colour rows: one byte table per channel, indexed by the work record's byte 6. */
extern u8  D_801F4D5C[];
extern u8  D_801F4D5D[];
extern u8  D_801F4D5E[];
/* D_801F4D68 */
extern u8  g_AreaModeHandlers[];
extern u8  D_801F4D78[];
extern u8  D_801F4D79[];
/* The vertex triplets the curtain projects: x, y and z bytes, four per quad. */
extern s8  D_801F4D94[][4][3];
/* The quad table the curtain walks: eight entries per variant, a word each. */
extern u32 D_801F4DF4[][2];
extern s8  D_801F4E34[][2][2];

/* func_801F3AE4 */
void Area_DoorPairDrawLeaf(u16 angle, s32 pos, s32 variant);

extern u8 D_801F4D80[];

extern u8 D_801F4E54[];
extern u8 D_801F4E6C[];
extern u8 D_801F4E70[];
extern u8 D_801F4E74[];
/* The ground patch tables Area_LightColumnDrawGlow samples by mode: cell x, cell y, height and radius. */
extern u8 D_801F4E78[];
extern u8 D_801F4E7C[];
extern u8 D_801F4E80[];
extern u8 D_801F4E84[];

/* func_801F4C28 */
s32  Area_TestArriveTrigger(s32 x, s32 y);
/* func_801F2EC0 */
void Area_BeamBarrierTurnParty(void);
/* func_801F41F0 */
void Area_LightColumnCopyFrame(s32 page, s32 column);

/* func_801F302C */
void Area_BeamBarrierDrawBeam(s32* first, s32* second, Actor* task);
/* func_801F3274 */
void Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle);
/* func_801F3434 */
void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2);
/* func_801F4258 */
void Area_LightColumnDrawGlow(s32 mode);

/* Start the scripted move off the ledge: face `facing`, then take the high-ledge
 * route the event byte and the actor type pick. Every change must verify
 * Area_StartMoveDown and Area_StartMoveUp. */
static inline void Area_StartScriptedMove(u8 facing) {
    SELF(Actor)->direction = facing;
    g_ScriptState->steps   = D_8014686B * 4;
    if (g_ScriptState->steps != 0) {
        if (Actor_GetOwner() != 2) {
            Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
            g_ScriptState->flags |= 0x80;
        } else {
            Area_SetFacingOffsetX(SELF(Actor)->direction);
            g_AreaCameraHeightDelta = 0;
            g_ScriptState->flags |= 0x40;
        }
    }
    SELF(Actor)->vel.z            = 0;
    COORD_INT(SELF(Actor)->pos.z) = 1152;
}

#endif
