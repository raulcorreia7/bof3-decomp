#ifndef OVERLAY_BOSS_BOSS055_16_H
#define OVERLAY_BOSS_BOSS055_16_H

/* The boss/boss055/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

#include "overlays/battle/battle.h"

/* The ten script ids a phase starts, picked by g_Battle.unk_DE. */
typedef union Boss055ScriptIds {
    s8 id[10];
    u8 byte[10];
} Boss055ScriptIds;

ASSERT_SIZE(Boss055ScriptIds, 10);

extern Boss055ScriptIds D_800C1804;
extern Boss055ScriptIds D_800C1810;
extern Boss055ScriptIds D_800C181C;
extern Boss055ScriptIds D_800C1828;
extern Boss055ScriptIds D_800C1834;
extern Boss055ScriptIds D_800C1840;
extern Callback         D_800C184C[];
extern Boss055ScriptIds D_800C1858;
extern u8               D_800C34F0[];
extern u16              D_800C34FC[];
extern u8               D_800C352C[];
/* D_800C356C */
extern Callback         g_BossModeRoutines[];
/* D_800C359C */
extern Callback         g_BossStepRoutines[];
/* D_800C35A4 */
extern Callback         g_BossStep2Routines[];
extern Callback         D_800C35AC[];
extern Callback         D_800C35B4[];
extern Callback         D_800C35CC[];
/* D_800C35EC */
extern Callback         g_BossEnemyScriptModeRoutines[];
extern Callback         D_800C35F8[];
/* D_801EB630 */

u8 Battle_IsEnemyBlocked(void);
u8 Battle_IsEnemyBlockedOnce(void);

extern Pos2     D_800C34D4[];
extern Callback D_800C35D8[];
extern Callback g_BossEffectModeRoutines[];

#endif
