#ifndef OVERLAY_SCENARIO_SCENA05_00_H
#define OVERLAY_SCENARIO_SCENA05_00_H

/* The scenario/scena05/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "sys/exe.h"

/* The scene starter func_801FD178 and func_801FD208 share. Every change must keep both members matching. */
#define SCENA05_START_SCENE(event_flag, timer)                                      \
    if (SYS_TestFlag(g_SceneFlags, 6) == 0 || SYS_TestFlag(g_SceneFlags, 9) != 0) { \
        return -1;                                                                  \
    }                                                                               \
    SYS_SetFlag(g_SceneEventFlags, event_flag);                                     \
    Game_SetScriptActive();                                                         \
    g_ScriptVars[2] = 0;                                                            \
    g_ScriptVars[3] = 0;                                                            \
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));                                        \
    g_ScenarioState.step     = timer;                                               \
    g_ScenarioState.timer_06 = 0;                                                   \
    return 1

extern u32 D_801F6C00;
/* D_801FD5A8 */

/* D_801FD5B4 */
extern Callback g_SceneActorModeRoutines[];
extern u8       D_801FD5C0[];

/* D_801FD5DC */
extern Callback g_SceneFrameRoutines[];
/* D_801FD5E8 */
extern Callback g_SceneStateRoutines[];
/* D_801FD644 */

extern u8 D_801FD668;
extern s8 (*D_801FD674[])(void);

void func_801F7660(s32 x, s32 y, s32 z, u16 angle);

/* Start the scene script at state 13 with its variables and first step cleared. */
#define SCENE_ENTER_STATE_13()     \
    Game_SetScriptActive();        \
    g_ScriptVars[0]          = 0;  \
    g_ScriptVars[1]          = 0;  \
    g_ScriptVars[2]          = 0;  \
    g_ScriptVars[3]          = 0;  \
    g_ScenarioState.step     = 0;  \
    g_ScenarioState.state_04 = 13;

void func_801FC808(void);

#endif
