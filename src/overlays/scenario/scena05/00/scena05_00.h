#ifndef OVERLAY_SCENARIO_SCENA05_00_H
#define OVERLAY_SCENARIO_SCENA05_00_H

/* The scenario/scena05/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "sys/exe.h"

/* The scene starter func_801FD178 and func_801FD208 share. Every change must keep both members matching. */
#define SCENA05_START_SCENE(event_flag, next_step)                                  \
    if (SYS_TestFlag(g_SceneFlags, 6) == 0 || SYS_TestFlag(g_SceneFlags, 9) != 0) { \
        return -1;                                                                  \
    }                                                                               \
    SYS_SetFlag(g_SaveData.scene_event_flags, event_flag);                          \
    Game_SetScriptActive();                                                         \
    g_ScriptVars[2] = 0;                                                            \
    g_ScriptVars[3] = 0;                                                            \
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));                                        \
    g_ScenarioState.sub_step = next_step;                                           \
    g_ScenarioState.timer    = 0;                                                   \
    return 1

/* D_801FD5A8 */

/* D_801FD5C0 */
extern u8 g_SceneContestSeedIds[];

/* D_801FD644 */

/* D_801FD668 */
extern u8 g_SceneDumpCellTriggers;
extern s8 (*g_SceneDumpCellHandlers[])(void);

/* Start the scene script at state 13 with its variables and first step cleared. */
#define SCENE_ENTER_STATE_13()     \
    Game_SetScriptActive();        \
    g_ScriptVars[0]          = 0;  \
    g_ScriptVars[1]          = 0;  \
    g_ScriptVars[2]          = 0;  \
    g_ScriptVars[3]          = 0;  \
    g_ScenarioState.sub_step = 0;  \
    g_ScenarioState.step     = 13;

/* func_801FC808 */
void Scene_DetectArenaPartner(void);

void Scene_ContestFirstFightRun(void);
void Scene_EmitaiFightRun(void);
void Scene_RunGarrMatch(void);
void Scene_ShowGarrPrompt(void);
void Scene_ModeEnterArea(void);
void Scene_ModeIdle(void);
void Scene_ModeIdle_801F8554(void);
void Scene_ModeIdle_801F855C(void);
void Scene_ModeIdle_801F989C(void);
void Scene_ModeRun(void);
void Scene_InitContestChapter(void);
/* func_801F8430 */
void Scene_RunCafeVisit(void);
/* func_801F9384 */
void Scene_SwapArenaPartner(void);
/* func_801F96E0 */
void Scene_PromptArenaEntry(void);
/* func_801FC380 */
void Scene_RunContestEnding(void);
/* func_801FC6A8 */
void Scene_RunArenaPan(void);
/* func_801FC778 */
void Scene_ShowArenaClosed(void);

#endif
