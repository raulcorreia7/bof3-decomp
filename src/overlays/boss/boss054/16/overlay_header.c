#include "boss054_16.h"

/* D_800C1800 */
OverlayHeader  g_EmiOverlayHeader = {0x13F};
ModeHandlers10 D_800C1804         = {
    {GUEST_FN(Boss_StartBarrageAnim), GUEST_FN(Boss_WaitBarrageSound), GUEST_FN(Boss_EndBarrageWindup),
     GUEST_FN(Boss_SpawnBarrageDrop), GUEST_FN(Boss_WaitBarrageHit), GUEST_FN(Boss_SpawnBarrageDrop),
     GUEST_FN(Boss_WaitBarrageHit), GUEST_FN(Boss_SpawnBarrageDrop), GUEST_FN(Boss_WaitBarrageHit),
     GUEST_FN(Effect_StartPlaying)}
};
StepHandlers3 D_800C182C = {
    {GUEST_FN(Boss_InitDropProjectile), GUEST_FN(Boss_FallDropProjectile), GUEST_FN(Boss_HitDropProjectile)}
};
