#ifndef OVERLAY_BOSS_BOSS001_13_H
#define OVERLAY_BOSS_BOSS001_13_H

/* The boss/boss001/13 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C217C */
extern u8           g_BossLeaderScripts[];
/* D_800C2188 */
extern u8           g_BossLeaderCharredScripts[];
/* D_800C2194 */
extern u8           g_BossPartnerScripts[];
/* D_800C21A0 */
extern u8           g_BossPartnerCharredScripts[];
/* D_800C21AC */
extern u16          g_BossLeaderSoundIds[];
/* D_800C21B4 */
extern u16          g_BossPartnerSoundIds[];
/* D_800C2204 */
extern Callback     g_BossCollapseStepHandlers[];
/* D_800C2210 */
extern Callback     g_BossLeaderScriptHandlers[];
/* D_800C221C */
extern Callback     g_BossPartnerModeHandlers[];
/* D_800C2264 */
extern Callback     g_BossPartnerCollapseHandlers[];
/* Battle RAM cell cleared by the mode start; the block around it belongs to include/battle/records.h, which does not name this halfword yet. */
extern volatile u16 D_801463BE;
/* D_801EB630 */

/* The three battle hooks the image installs; the addresses are in config/symbols/emi+boss+boss001+13.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Battle_EnemyRunHPChange(void);

#endif
