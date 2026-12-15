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

extern Boss055ScriptIds g_BossLowerLayerScripts;
extern Boss055ScriptIds g_BossUpperLayerScripts;
extern Boss055ScriptIds g_BossCoreLayerScripts;
extern Boss055ScriptIds g_BossCastOverlayScripts;
extern Boss055ScriptIds g_BossStrikeOverlayScripts;
extern Boss055ScriptIds g_BossReactOverlayScripts;
extern Callback         g_BossHolocaustStepHandlers[];
extern Boss055ScriptIds g_BossHolocaustOverlayScripts;
extern Pos2             g_BossEffectOffsets[];
extern u8               g_BossEnemyScript[];
extern u16              g_BossSoundAndPaletteWords[];
extern u8*              g_BossPaletteAnimFrames[];
/* D_800C35A4 */
extern Callback         g_BossStrikeSubStepHandlers[];
extern Callback         g_BossStrikeStepHandlers[];
extern Callback         g_BossHitStepHandlers[];
extern Callback         g_BossCastStepHandlers[];
extern Callback         g_BossMagicStepHandlers[];
/* D_800C35F8 */
extern Callback         g_BossEffectModeHandlers[];
/* D_801EB630 */

u8 Battle_IsEnemyBlocked(void);
u8 Battle_IsEnemyBlockedOnce(void);

void Boss_InitHolocaustOverlay(void);
void Boss_WaitHolocaustOverlay(void);
void Boss_EndHolocaustOverlay(void);

#endif
