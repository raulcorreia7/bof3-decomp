#include "magic015_00.h"

/* D_801EEC04 */
BMagicFlyingKickModeHandlers g_BMagicChargeTaskModeHandlers ALIGNED(4) = {{(Callback)BMagic_ChargeInit, (Callback)BMagic_ChargeEnd, (Callback)Effect_StartPlaying, (Callback)Effect_PlayOnce}};
/* D_801EEC14 */
BMagicFlyingKickModeHandlers g_BMagicAirRaidModeHandlers    ALIGNED(4) = {
    {(Callback)BMagic_ChargeCopyBattler, (Callback)BMagic_ChargeEnd_801EF594, (Callback)Effect_StartPlaying_801EF610, (Callback)Effect_PlayOnce}};
/* D_801EEC24 */
BMagicFlyingKickModeHandlers g_BMagicFlyingKickTaskModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_FlyingKickInit, (Callback)BMagic_FlyingKickEnd, (Callback)Effect_StartPlaying_801EF9B0, (Callback)Effect_PlayOnce}};
/* D_801EEC34 */
BMagicChargeLeadStepHandlers g_BMagicChargeLeadStepHandlers   ALIGNED(4) = {{(Callback)BMagic_ChargeLeadStart, (Callback)BMagic_ChargeLeadWaitAnim, (Callback)BMagic_ChargeLeadStrike,
                                                                             (Callback)BMagic_ChargeLeadReturn, (Callback)BMagic_ChargeLeadWaitTrail, (Callback)BMagic_ChargeLeadStretch,
                                                                             (Callback)BMagic_ChargeLeadRestore, (Callback)Effect_End}};
/* D_801EEC54 */
BMagicChargeTrailStepHandlers g_BMagicChargeTrailStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_ChargeTrailStart, (Callback)BMagic_ChargeTrailWaitAnim, (Callback)BMagic_ChargeTrailApproach, (Callback)BMagic_ChargeTrailReturn, (Callback)Effect_TickDownAndClear}};
/* D_801EEC68 */
Callback g_BMagicChargeImageStepHandlers[7] ALIGNED(4)     = {(Callback)BMagic_ChargeImageStart, (Callback)BMagic_ChargeImageRise,   (Callback)BMagic_ChargeImageStrike,
                                                              (Callback)BMagic_ChargeImageFall,  (Callback)BMagic_ChargeImageRejoin, (Callback)BMagic_FlyingKickImageRejoin_801F0A94,
                                                              (Callback)BMagic_ChargeImageFade};
/* D_801EEC84 */
Callback g_BMagicFlyingKickImageStepHandlers[7] ALIGNED(4) = {(Callback)BMagic_FlyingKickImageStart, (Callback)BMagic_FlyingKickImageRise,   (Callback)BMagic_FlyingKickImageStrike,
                                                              (Callback)BMagic_FlyingKickImageFall,  (Callback)BMagic_FlyingKickImageRejoin, (Callback)BMagic_FlyingKickImageFade,
                                                              (Callback)Effect_End_801F1230};
