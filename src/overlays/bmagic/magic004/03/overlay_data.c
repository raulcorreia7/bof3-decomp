#include "magic004_03.h"

u8       D_801EFE10[36] ALIGNED(4) = {0x10, 0x10, 0x00, 0x10, 0x04, 0x04, 0x10, 0x10, 0x10, 0x04, 0x10, 0x04,
                                      0x08, 0x08, 0x10, 0x10, 0x04, 0x04, 0x08, 0x08, 0x08, 0x08, 0x00, 0x08,
                                      0x10, 0x04, 0x04, 0x08, 0x08, 0x10, 0x10, 0x10, 0x00, 0x08, 0x08, 0x08};
/* D_801EFE34 */
u8       g_BMagicElementalStrikePlaceStepHandlers[12] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x0F, 0x00,
                                                                    0x00, 0x1E, 0x00, 0x00, 0x00, 0x00};
/* D_801EFE40 */
u16      g_BMagicElementalStrikeHitCues[12] ALIGNED(4)           = {0x0101, 0x0101, 0x0000, 0x0101, 0x0102, 0x0101,
                                                                    0x0101, 0x0102, 0x0000, 0x0000, 0x0000, 0x0000};
/* D_801EFE58 */
Callback g_BMagicEffectModeHandlers[2] ALIGNED(4)                = {(Callback)BMagic_ElementalStrikeCopyUpdate,
                                                                    (Callback)BMagic_UpdateStep};
/* D_801EFE60 */
Callback BMagic_StepHandlers[3] ALIGNED(4)                       = {(Callback)Effect_StepWhileTickUnderTwo,
                                                                    (Callback)BMagic_ElementalStrikePlaceAtActor,
                                                                    (Callback)BMagic_ElementalStrikeBurst};
