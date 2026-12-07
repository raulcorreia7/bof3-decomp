#ifndef OVERLAY_SCENARIO_SCENA06_00_H
#define OVERLAY_SCENARIO_SCENA06_00_H

/* The scenario/scena06/00 overlay's local declarations. Only this image
 * includes the file. */

#include "engine/slus/slus.h"
#include "overlays/scenario/scenario.h"
#include "sys/exe.h"

/* func_801FD29C */
void Scene_InitBeydStats(void);

extern s8                    D_8014865F;
extern u8                    D_80148660;
extern u8                    D_8018E244;
/* D_801FE3BC */
extern u8                    g_PartySlotSelection[];
/* D_801FE3D8 */
extern Callback              g_SceneRhapalaModes[];
/* D_801FE42C */
/* D_801FE464 */
extern u8                    g_SceneBeydStats[8];
/* D_801FE46C */
extern ActorMovementCallback g_SceneJumpCallbacks[];

/* D_801FE478 */
extern u8 g_SceneRhapalaCells;
extern s8 (*g_SceneRhapalaHooks[])(void);
/* D_801FE4E4 */
extern u8 g_SceneSavedPartySize;
/* D_801FE4EC */
extern u8 g_SceneSavedBattleOrder[];

/* func_801FCB80 */
void Scene_SeedRhapalaActor(s32 script_id);
/* func_801FCD38 */
void Scene_SyncRhapalaParty(void);

void Scene_RunLighthouseBoss(void);
void Scene_RunBeaconLight(void);
void Scene_RunBeydSparring(void);
void Scene_RunZigDuel(void);
void Scene_RunBeydReward(void);
void Scene_BeydTrainingRun(void);
void Scene_RunFlameChrysm(void);
void Scene_RunMaekyssGorge(void);
void Scene_RunGenerator(void);
void Scene_ModeIdle(void);
void Scene_RunBeydGearLoot(void);
void Scene_RunCheckpoint(void);
void Scene_WyndiaCastleRun(void);

#endif
