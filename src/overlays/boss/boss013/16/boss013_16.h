#ifndef OVERLAY_BOSS_BOSS013_16_H
#define OVERLAY_BOSS_BOSS013_16_H

/* The boss/boss013/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C25D8 */
extern u8          g_BossCaptorScripts[];
/* D_800C25E4 */
extern u8          g_BossSidekickScripts[];
/* D_800C25F0 */
extern u8          g_BossNinaCaptiveScripts[];
/* D_800C25FC */
extern u8          g_BossNinaRevealedScripts[];
/* D_800C2608 */
extern u16         g_BossCaptorSoundIds[];
/* D_800C2610 */
extern u16         g_BossSidekickSoundIds[];
/* D_800C2618 */
extern u16         g_BossNinaSoundIds[];
/* D_800C2650 */
extern Callback    g_BossCaptorScriptHandlers[];
/* D_800C265C */
extern Callback    g_BossSidekickModeHandlers[];
/* D_800C26E0 */
extern u8          g_BossNinaEscapeTurns;
extern u8          D_80146322;
/* The selection-type byte: battle/records.h names the cell as g_Battle.active_battler but declares only the 6375 byte. */
extern u8          D_80181B11;
extern PartyMember D_801EB860;

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss013+16.toml. */

/* func_800C18FC */
void Boss_RunCaptorScript(s32 mode);

void Boss_DoNothing(void);
/* func_800C1A04 */
void Boss_KeepCaptorAlive(void);

void Battle_EnemyEndEscape(void);

#endif
