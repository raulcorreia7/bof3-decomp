#ifndef OVERLAY_SCENARIO_SCENA06_00_H
#define OVERLAY_SCENARIO_SCENA06_00_H

/* The scenario/scena06/00 overlay's local declarations. Only this image
 * includes the file. */

#include "engine/slus/slus.h"
#include "overlays/scenario/scenario.h"
#include "sys/exe.h"

void func_801FD29C(void);

extern u16                   D_80146258;
extern s8                    D_8014865F;
extern u8                    D_80148660;
extern u8                    D_8018E244;
/* D_801FE3BC */
extern u8                    g_PartySlotSelection[];
extern Callback              D_801FE3D8[];
/* D_801FE42C */
extern u8                    D_801FE464[8];
extern ActorMovementCallback D_801FE46C[];

extern u8 D_801FE478;
extern s8 (*D_801FE48C[])(void);
extern u8 D_801FE4E4;
extern u8 D_801FE4EC[];

void func_801FCB80(s32 variant);
void func_801FCD38(void);

void Scene_Battle28Part1Run(void);
void Scene_Battle28Part2Run(void);
void Scene_BeydBattlesPart1Run(void);
void Scene_BeydBattlesPart2Run(void);
void Scene_BeydBattlesPart3Run(void);
void Scene_BeydTrainingRun(void);
void Scene_MaekyssGorgePart1Run(void);
void Scene_MaekyssGorgePart2Run(void);
void Scene_MaekyssGorgePart3Run(void);
void Scene_ModeIdle(void);
void Scene_RhapalaCheckpointPart1Run(void);
void Scene_RhapalaCheckpointPart2Run(void);
void Scene_RhapalaDockPart1Run(void);
void Scene_RhapalaDockPart2Run(void);
void Scene_RhapalaDockPart3Run(void);
void Scene_RhapalaDockPart4Run(void);
void Scene_RhapalaDockPart5Run(void);
void Scene_WyndiaCastleRun(void);

#endif
