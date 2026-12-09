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
GuestCallback g_BMagicChargeImageStepHandlers[7] ALIGNED(4) = {
    GUEST_CELL(BMagic_ChargeImageStart),  GUEST_CELL(BMagic_ChargeImageRise),
    GUEST_CELL(BMagic_ChargeImageStrike), GUEST_CELL(BMagic_ChargeImageFall),
    GUEST_CELL(BMagic_ChargeImageRejoin), GUEST_CELL(BMagic_FlyingKickImageRejoin_801F0A94),
    GUEST_CELL(BMagic_ChargeImageFade)};
/* D_801EEC84 */
GuestCallback g_BMagicFlyingKickImageStepHandlers[7] ALIGNED(4) = {
    GUEST_CELL(BMagic_FlyingKickImageStart),  GUEST_CELL(BMagic_FlyingKickImageRise),
    GUEST_CELL(BMagic_FlyingKickImageStrike), GUEST_CELL(BMagic_FlyingKickImageFall),
    GUEST_CELL(BMagic_FlyingKickImageRejoin), GUEST_CELL(BMagic_FlyingKickImageFade),
    GUEST_CELL(Effect_End_801F1230)};
