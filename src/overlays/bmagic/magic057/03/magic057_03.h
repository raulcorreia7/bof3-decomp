#ifndef OVERLAY_BMAGIC_MAGIC057_03_H
#define OVERLAY_BMAGIC_MAGIC057_03_H

/* The bmagic/magic057/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern BattleEffect* volatile D_801EC2E0;

/* The effects the task spawns: header.mode picks the routine g_BMagicBoneDanceEffectModeHandlers runs. */
typedef enum BMagicBoneDanceEffectMode {
    BMAGIC_BONE_DANCE_EFFECT_BONE,
    BMAGIC_BONE_DANCE_EFFECT_SHAKE,
    BMAGIC_BONE_DANCE_EFFECT_GROUND
} BMagicBoneDanceEffectMode;

/* The bones the task spawns, the bounces of each and the shakes of the camera. */
#define BMAGIC_BONE_DANCE_BONE_COUNT   32
#define BMAGIC_BONE_DANCE_BONE_BOUNCES 3
#define BMAGIC_BONE_DANCE_SHAKE_COUNT  3

/* D_801EEC10 */
extern const StepHandlers4 g_BMagicBoneDanceTaskStepHandlers;
/* D_801EEC20 */
extern const StepHandlers3 g_BMagicBoneDanceEffectModeHandlers;
/* D_801EEC2C */
extern const StepHandlers3 g_BMagicBoneDanceBoneStepHandlers;
/* D_801EEC38 */
extern const StepHandlers3 g_BMagicBoneDanceShakeStepHandlers;
/* D_801EEC44 */
extern const StepHandlers3 g_BMagicBoneDanceGroundStepHandlers;

/* D_801EFADC */
extern u8 g_BMagicBoneDanceShakeFrames[];

/* The shake phase handlers BMagic_BoneDanceShakeRun runs on byte 0x03. */

void BMagic_BoneDanceBoneBounce(void);
void BMagic_BoneDanceBoneEnd(void);
void BMagic_BoneDanceBoneStart(void);
void BMagic_BoneDanceBoneUpdate(void);
void BMagic_BoneDanceGroundFollow(void);
void BMagic_BoneDanceGroundStart(void);
void BMagic_BoneDanceGroundUpdate(void);
void BMagic_BoneDanceShakeRun(void);
void BMagic_BoneDanceShakeStart(void);
void BMagic_BoneDanceShakeUpdate(void);
void BMagic_BoneDanceSpawnBones(void);
void BMagic_BoneDanceStart(void);
void BMagic_BoneDanceWaitBones(void);
void BMagic_BoneDanceWaitShake(void);
void Effect_End(void);
void Effect_End_801EF81C(void);

#endif
