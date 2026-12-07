#ifndef OVERLAY_SCENARIO_SCENA02_00_H
#define OVERLAY_SCENARIO_SCENA02_00_H

/* The scenario/scena02/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "sys/exe.h"

extern u8                 D_801460FB;
/* D_801FE26C */
extern u8                 g_PartySlotSelection[];
/* D_801FE288 */
extern Callback           g_SceneManorFrameHandlers[];
/* D_801FE304 */
extern SceneActorCallback g_SceneManorActorHandlers[66];

/* The party-in-range triggers of scenario_triggers.c: while g_GameCellType is 0, start Scene_ManorAreaPart2Begin when the party position (g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed) lies inside a window around g_Actors[actor_id]. Each macro is one window shape; the members differ only in the distances. */

/* Within `y_pad` of the actor's y, and from its x to `x_len` past it. */
#define SCENA02_TRIGGER_NEAR_Y(actor_id, y_pad, x_len)                                                                                                                    \
    {                                                                                                                                                                     \
        if (g_GameCellType == 0) {                                                                                                                                        \
            if (g_Actors[actor_id].pos.y.fixed + (y_pad) >= g_Game.members[0].pos.y.fixed && g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - (y_pad) && \
                g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed && g_Actors[actor_id].pos.x.fixed + (x_len) >= g_Game.members[0].pos.x.fixed) {           \
                Scene_TriggerGuardCapture();                                                                                                                              \
            }                                                                                                                                                             \
        }                                                                                                                                                                 \
    }

/* Within `x_pad` of the actor's x, and from its y to `y_len` past it. */
#define SCENA02_TRIGGER_NEAR_X(actor_id, x_pad, y_len)                                                                                                                    \
    {                                                                                                                                                                     \
        if (g_GameCellType == 0) {                                                                                                                                        \
            if (g_Actors[actor_id].pos.x.fixed + (x_pad) >= g_Game.members[0].pos.x.fixed && g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - (x_pad) && \
                g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed && g_Actors[actor_id].pos.y.fixed + (y_len) >= g_Game.members[0].pos.y.fixed) {           \
                Scene_TriggerGuardCapture();                                                                                                                              \
            }                                                                                                                                                             \
        }                                                                                                                                                                 \
    }

/* From `y_below` under to `y_above` over the actor's y, and from its x to `x_len` past it. */
#define SCENA02_TRIGGER_BAND_Y(actor_id, y_above, y_below, x_len)                                                                                                             \
    {                                                                                                                                                                         \
        if (g_GameCellType == 0) {                                                                                                                                            \
            if (g_Actors[actor_id].pos.y.fixed + (y_above) >= g_Game.members[0].pos.y.fixed && g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - (y_below) && \
                g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed && g_Actors[actor_id].pos.x.fixed + (x_len) >= g_Game.members[0].pos.x.fixed) {               \
                Scene_TriggerGuardCapture();                                                                                                                                  \
            }                                                                                                                                                                 \
        }                                                                                                                                                                     \
    }

/* From `x_len` before the actor's x up to it, and within `y_pad` of its y. */
#define SCENA02_TRIGGER_BEHIND_X(actor_id, x_len, y_pad)                                                                                                                  \
    {                                                                                                                                                                     \
        if (g_GameCellType == 0) {                                                                                                                                        \
            if (g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - (x_len) && g_Actors[actor_id].pos.x.fixed >= g_Game.members[0].pos.x.fixed &&           \
                g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - (y_pad) && g_Actors[actor_id].pos.y.fixed + (y_pad) >= g_Game.members[0].pos.y.fixed) { \
                Scene_TriggerGuardCapture();                                                                                                                              \
            }                                                                                                                                                             \
        }                                                                                                                                                                 \
    }

/* func_801FBF94 */
void Scene_TestPartyNearY(u8 actor_id);
/* func_801FC044 */
void Scene_TestPartyBehindX(u8 actor_id);
/* func_801FC0F4 */
void Scene_CheckGuardSouth(u8 actor_id);
/* func_801FC1A4 */
void Scene_CheckGuardNorth(u8 actor_id);
/* func_801FC25C */
void Scene_TestPartyNearY_801FC25C(u8 actor_id);
/* func_801FC308 */
void Scene_CheckGuardAhead(u8 actor_id);
/* func_801FC3B4 */
void Scene_TestPartyBehindX_801FC3B4(s32 actor_id);
/* func_801FC46C */
void Scene_TestPartyNearY_801FC46C(u8 actor_id);
/* func_801FC518 */
void Scene_TestPartyBandY(s32 actor_id);
/* func_801FC5D0 */
void Scene_TestPartyBandY_801FC5D0(s32 actor_id);
/* func_801FC688 */
void Scene_TestPartyNearX(u8 actor_id);
/* func_801FC734 */
void Scene_TestPartyNearX_801FC734(u8 actor_id);
/* func_801FC7E4 */
void Scene_CheckAlarmTrigger(void);
/* func_801FC9CC */
void Scene_CheckAlarmRepeat(void);
/* func_801FCBDC */
void Scene_ShakeManorCamera(s32 delta);

/* D_80146258: the world input/scheduler lock word; retail reads and writes it as a halfword. */
/* D_80146871: g_ScenarioState.flags_01; retail folds its address into each access. */
extern u8 D_80146871;

/* Starts the scene script 0x1A with the camera shake state cleared. */
#define SCENA02_START_SCRIPT_1A()    \
    Game_SetScriptActive();          \
    *g_ScriptVars            = 0x23; \
    g_ScriptVars[1]          = 0;    \
    g_ScriptVars[2]          = 0;    \
    g_ScriptVars[3]          = 0;    \
    g_ScenarioState.sub_step = 0;    \
    g_ScenarioState.step     = 0x1A

/* func_801FBF24 */
void Scene_StepCourtyardSwitch(void);
/* func_801FD6FC */
void Scene_ReturnMemberSkills(u8 character);

#endif
