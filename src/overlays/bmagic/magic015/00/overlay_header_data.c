#include "magic015_00.h"

/* D_801EEC04 */
BMagicFlyingKickModeHandlers g_BMagicChargeTaskModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_ChargeInit), GUEST_CELL(BMagic_ChargeEnd), GUEST_CELL(Effect_StartPlaying),
     GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC14 */
BMagicFlyingKickModeHandlers g_BMagicAirRaidModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_ChargeCopyBattler), GUEST_CELL(BMagic_ChargeEnd_801EF594),
     GUEST_CELL(Effect_StartPlaying_801EF610), GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC24 */
BMagicFlyingKickModeHandlers g_BMagicFlyingKickTaskModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_FlyingKickInit), GUEST_CELL(BMagic_FlyingKickEnd), GUEST_CELL(Effect_StartPlaying_801EF9B0),
     GUEST_CELL(Effect_PlayOnce)}
};
/* D_801EEC34 */
BMagicChargeLeadStepHandlers g_BMagicChargeLeadStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_ChargeLeadStart), GUEST_CELL(BMagic_ChargeLeadWaitAnim), GUEST_CELL(BMagic_ChargeLeadStrike),
     GUEST_CELL(BMagic_ChargeLeadReturn), GUEST_CELL(BMagic_ChargeLeadWaitTrail), GUEST_CELL(BMagic_ChargeLeadStretch),
     GUEST_CELL(BMagic_ChargeLeadRestore), GUEST_CELL(Effect_End)}
};
/* D_801EEC54 */
BMagicChargeTrailStepHandlers g_BMagicChargeTrailStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_ChargeTrailStart), GUEST_CELL(BMagic_ChargeTrailWaitAnim),
     GUEST_CELL(BMagic_ChargeTrailApproach), GUEST_CELL(BMagic_ChargeTrailReturn),
     GUEST_CELL(Effect_TickDownAndClear)}
};
/* D_801EEC68 */
Callback g_BMagicChargeImageStepHandlers[7] ALIGNED(4) = {
    (Callback)BMagic_ChargeImageStart,  (Callback)BMagic_ChargeImageRise,
    (Callback)BMagic_ChargeImageStrike, (Callback)BMagic_ChargeImageFall,
    (Callback)BMagic_ChargeImageRejoin, (Callback)BMagic_FlyingKickImageRejoin_801F0A94,
    (Callback)BMagic_ChargeImageFade};
/* D_801EEC84 */
Callback g_BMagicFlyingKickImageStepHandlers[7] ALIGNED(4) = {
    (Callback)BMagic_FlyingKickImageStart,  (Callback)BMagic_FlyingKickImageRise,
    (Callback)BMagic_FlyingKickImageStrike, (Callback)BMagic_FlyingKickImageFall,
    (Callback)BMagic_FlyingKickImageRejoin, (Callback)BMagic_FlyingKickImageFade,
    (Callback)Effect_End_801F1230};
