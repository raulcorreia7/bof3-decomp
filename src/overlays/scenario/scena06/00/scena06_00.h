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
extern u32                   D_801F6C00;
/* D_801FE3BC */
extern u8                    g_PartySlotSelection[];
extern Callback              D_801FE3D8[];
/* D_801FE3E4 */
extern Callback              g_SceneStateRoutines[];
/* D_801FE42C */
extern u8                    D_801FE464[8];
extern ActorMovementCallback D_801FE46C[];

extern u8 D_801FE478;
extern s8 (*D_801FE48C[])(void);
extern u8 D_801FE4E4;
extern u8 D_801FE4EC[];

void func_801FCB80(s32 variant);
void func_801FCD38(void);

#endif
