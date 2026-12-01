#include "magic057_03.h"

StepHandlers4 g_BMagicBoneDanceTaskStepHandlers   = {{BMagic_BoneDanceStart, BMagic_BoneDanceWaitShake, BMagic_BoneDanceSpawnBones, BMagic_BoneDanceWaitBones}};
StepHandlers3 g_BMagicBoneDanceEffectModeHandlers = {{BMagic_BoneDanceBoneUpdate, BMagic_BoneDanceShakeUpdate, BMagic_BoneDanceGroundUpdate}};
StepHandlers3 g_BMagicBoneDanceBoneStepHandlers   = {{BMagic_BoneDanceBoneStart, BMagic_BoneDanceBoneBounce, BMagic_BoneDanceBoneEnd}};
StepHandlers3 g_BMagicBoneDanceShakeStepHandlers  = {{BMagic_BoneDanceShakeStart, BMagic_BoneDanceShakeRun, Effect_End_801EF81C}};
StepHandlers3 g_BMagicBoneDanceGroundStepHandlers = {{BMagic_BoneDanceGroundStart, BMagic_BoneDanceGroundFollow, Effect_End}};
