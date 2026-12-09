#include "boss054_16.h"

/* D_800C1800 */
OverlayHeader  g_EmiOverlayHeader = {0x13F};
ModeHandlers10 D_800C1804         = {
    {GUEST_CELL(Boss_StartBarrageAnim), GUEST_CELL(Boss_WaitBarrageSound), GUEST_CELL(Boss_EndBarrageWindup),
     GUEST_CELL(Boss_SpawnBarrageDrop), GUEST_CELL(Boss_WaitBarrageHit), GUEST_CELL(Boss_SpawnBarrageDrop),
     GUEST_CELL(Boss_WaitBarrageHit), GUEST_CELL(Boss_SpawnBarrageDrop), GUEST_CELL(Boss_WaitBarrageHit),
     GUEST_CELL(Effect_StartPlaying)}
};
StepHandlers3 D_800C182C = {
    {GUEST_CELL(Boss_InitDropProjectile), GUEST_CELL(Boss_FallDropProjectile), GUEST_CELL(Boss_HitDropProjectile)}
};
