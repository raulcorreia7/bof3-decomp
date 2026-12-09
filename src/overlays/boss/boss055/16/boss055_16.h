#ifndef OVERLAY_BOSS_BOSS055_16_H
#define OVERLAY_BOSS_BOSS055_16_H

/* The boss/boss055/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* The ten script ids a phase starts, picked by g_Battle.work. */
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
extern GuestCallback    D_800C184C[];
extern Boss055ScriptIds D_800C1858;
extern Pos2             D_800C34D4[];
extern u8               D_800C34F0[];
extern u16              D_800C34FC[];
extern u8*              D_800C352C[];
/* D_800C35A4 */
extern GuestCallback    g_BossStrikeSubStepHandlers[];
extern GuestCallback    D_800C35AC[];
extern GuestCallback    D_800C35B4[];
extern GuestCallback    D_800C35CC[];
extern GuestCallback    D_800C35D8[];
/* D_800C35F8 */
extern GuestCallback    g_BossEffectModeHandlers[];
/* D_801EB630 */

u8 Battle_IsEnemyBlocked(void);
u8 Battle_IsEnemyBlockedOnce(void);

void Boss_InitHolocaustOverlay(void);
void Boss_WaitHolocaustOverlay(void);
void Boss_EndHolocaustOverlay(void);

#endif
