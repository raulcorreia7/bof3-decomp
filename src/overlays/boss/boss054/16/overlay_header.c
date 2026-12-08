#include "boss054_16.h"

/* D_800C1800 */
OverlayHeader  g_EmiOverlayHeader = {0x13F};
ModeHandlers10 D_800C1804         = {{Boss_StartBarrageAnim, Boss_WaitBarrageSound, Boss_EndBarrageWindup, Boss_SpawnBarrageDrop, Boss_WaitBarrageHit, Boss_SpawnBarrageDrop, Boss_WaitBarrageHit,
                                      Boss_SpawnBarrageDrop, Boss_WaitBarrageHit, Effect_StartPlaying}};
StepHandlers3  D_800C182C         = {{Boss_InitDropProjectile, Boss_FallDropProjectile, Boss_HitDropProjectile}};
