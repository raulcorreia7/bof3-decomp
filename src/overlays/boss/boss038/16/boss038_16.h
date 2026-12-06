#ifndef OVERLAY_BOSS_BOSS038_16_H
#define OVERLAY_BOSS_BOSS038_16_H

/* The boss/boss038/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C1C10 */
extern u8       g_BossEnemyScript[];
/* D_800C1C1C */
extern u16      g_BossEnemyActions[];
extern Callback g_BossAmmoniteEnemyScriptModeHandlers[];
extern Callback g_BossAmmoniteModeHandlers[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C192C(void);
void Boss_DoNothing_800C1934(void);
void Boss_DoNothing_800C1A1C(void);
void Boss_DoNothing_800C1A24(void);
void Boss_DoNothing_800C1A2C(void);

#endif
