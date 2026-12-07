#ifndef OVERLAY_BOSS_BOSS035_16_H
#define OVERLAY_BOSS_BOSS035_16_H

/* The boss/boss035/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1D04 */
extern u8       g_BossMainScripts[];
/* D_800C1D10 */
extern u8       g_BossPartnerScripts[];
/* D_800C1D1C */
extern u16      g_BossMainSoundIds[];
/* D_800C1D24 */
extern u16      g_BossPartnerSoundIds[];
/* D_800C1DA4 */
extern Callback g_BossThirdModeHandlers[];
/* D_800C1DD4 */
extern Callback g_BossThirdScriptHandlers[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18FC(void);
/* func_800C190C */
void Boss_ClearWindowBusy(void);

#endif
