#ifndef OVERLAY_BOSS_BOSS002_16_H
#define OVERLAY_BOSS_BOSS002_16_H

/* The boss/boss002/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1F9C */
extern u8            g_BossNueScripts[];
/* D_800C1FAC */
extern u16           g_BossNueSoundIds[];
/* D_800C1FB4 */
extern u16           g_BossSample1SoundIds[];
/* D_800C2000 */
extern GuestCallback g_BossNueCaveModeHandlers[];
/* D_800C2030 */
extern GuestCallback g_BossNueCaveHitStepHandlers[];
/* D_800C2048 */
extern GuestCallback g_BossNueCaveScriptHandlers[];
/* D_800C2054 */
extern GuestCallback g_BossSample1ModeHandlers[];
/* D_800C2084 */
extern GuestCallback g_BossSample1ScriptHandlers[];
/* D_801EB630 */

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss002+16.toml. */

/* func_800AC7D0 */
s32 Battle_FindActorByEntry(s32 entry_id);

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
