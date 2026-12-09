#ifndef OVERLAY_BOSS_BOSS035_16_H
#define OVERLAY_BOSS_BOSS035_16_H

/* The boss/boss035/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1D04 */
extern u8            g_BossGaistScripts[];
/* D_800C1D10 */
extern u8            g_BossTorchScripts[];
/* D_800C1D1C */
extern u16           g_BossGaistSoundIds[];
/* D_800C1D24 */
extern u16           g_BossTorchSoundIds[];
/* D_800C1D68 */
extern GuestCallback g_BossTorchModeHandlers[];
/* D_800C1D98 */
extern GuestCallback g_BossTorchScriptHandlers[];
/* D_800C1DA4 */
extern GuestCallback g_BossSample9ModeHandlers[];
/* D_800C1DD4 */
extern GuestCallback g_BossSample9ScriptHandlers[];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18FC(void);
/* func_800C190C */
void Boss_ClearWindowBusy(void);

#endif
