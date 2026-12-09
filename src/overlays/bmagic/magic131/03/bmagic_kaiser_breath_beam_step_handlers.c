#include "magic131_03.h"

/* D_801F1C24 */
GuestCallback g_BMagicKaiserBreathBeamStepHandlers[3] = {GUEST_CELL(BMagic_KaiserBreathBeamStart),
                                                         GUEST_CELL(BMagic_KaiserBreathBeamGrow),
                                                         GUEST_CELL(BMagic_KaiserBreathBeamEnd)};

/* D_801F1C30 */
GuestCallback g_BMagicKaiserBreathParticleModeHandlers[2] = {GUEST_CELL(BMagic_KaiserBreathUpdateOrb),
                                                             GUEST_CELL(BMagic_KaiserBreathUpdateSpark)};

/* D_801F1C38 */
u8 g_BMagicKaiserBreathOrbPhases[16] = {0x1E, 0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C,
                                        0x07, 0x08, 0x09, 0x0A, 0x00, 0x00, 0x00, 0x00};

/* D_801F1C48 */
GuestCallback g_BMagicKaiserBreathOrbStepHandlers[3] = {GUEST_CELL(BMagic_KaiserBreathOrbStart),
                                                        GUEST_CELL(BMagic_KaiserBreathOrbGrow),
                                                        GUEST_CELL(BMagic_KaiserBreathOrbEnd)};

/* D_801F1C54 */
u8 g_BMagicKaiserBreathSparkPhases[32] = {0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12,
                                          0x13, 0x14, 0x15, 0x16, 0x17, 0x3A, 0x3C, 0x00, 0x01, 0x02, 0x03,
                                          0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D};

/* D_801F1C74 */
u8 g_BMagicKaiserBreathSparkDepths[32] = {0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10,
                                          0x11, 0x12, 0x13, 0x14, 0x15, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12,
                                          0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C};

/* D_801F1C94 */
GuestCallback g_BMagicKaiserBreathSparkStepHandlers[3] = {GUEST_CELL(BMagic_KaiserBreathSparkStart),
                                                          GUEST_CELL(BMagic_KaiserBreathSparkGrow),
                                                          GUEST_CELL(BMagic_KaiserBreathSparkEnd)};
