#ifndef OVERLAY_BOSS_BOSS040_16_H
#define OVERLAY_BOSS_BOSS040_16_H

/* The boss/boss040/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1B28 */
extern u16           g_BossEnemySoundIds[];
/* D_800C1B6C */
extern GuestCallback g_BossHugeSlugModeHandlers[];
/* D_800C1B9C */
extern GuestCallback g_BossHugeSlugScriptHandlers[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18EC(void);
void Boss_DoNothing_800C18F4(void);
void Boss_DoNothing_800C19DC(void);
void Boss_DoNothing_800C19EC(void);

#endif
