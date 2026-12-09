#ifndef OVERLAY_BOSS_BOSS049_16_H
#define OVERLAY_BOSS_BOSS049_16_H

/* The boss/boss049/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1B28 */
extern u16           g_BossEnemySoundIds[];
/* D_800C1B6C */
extern GuestCallback g_BossManmoModeHandlers[];
/* D_800C1B9C */
extern GuestCallback g_BossManmoScriptHandlers[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18EC(void);
void Boss_DoNothing_800C18F4(void);
void Boss_DoNothing_800C19DC(void);
void Boss_DoNothing_800C19E4(void);
void Boss_DoNothing_800C19EC(void);

#endif
