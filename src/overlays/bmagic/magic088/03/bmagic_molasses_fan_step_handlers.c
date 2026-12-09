#include "magic088_03.h"

/* D_801EFFE0 */
u8 g_BMagicMolassesWaveBandColors[4][6][3] = {
    {{10, 10, 0}, {5, 8, 0},  {3, 6, 0}, {2, 4, 0}, {1, 2, 0}, {0, 1, 0}},
    {{6, 0, 10},  {5, 0, 9},  {4, 0, 8}, {3, 0, 7}, {2, 0, 6}, {1, 0, 5}},
    {{10, 0, 10}, {8, 0, 5},  {6, 0, 3}, {4, 0, 2}, {2, 0, 1}, {1, 0, 0}},
    {{0, 12, 12}, {0, 10, 6}, {0, 8, 3}, {0, 6, 2}, {0, 4, 1}, {0, 2, 0}}
};

/* D_801F0028 */
GuestCallback g_BMagicEffectModeHandlers[2] = {GUEST_CELL(BMagic_MolassesFanUpdate),
                                               GUEST_CELL(BMagic_MolassesWaveUpdate)};

/* D_801F0030 */
GuestCallback g_BMagicMolassesFanStepHandlers[3] = {
    GUEST_CELL(Effect_CountUpAndStep), GUEST_CELL(Effect_StepWhileTickUnderTwo), GUEST_CELL(Effect_TickOnTimerZero)};

/* D_801F003C */
s32 g_BMagicMolassesBandPhases[8] = {0, 0, 8, 8, 16, 16, 0, 0};

/* D_801F005C */
GuestCallback g_BMagicMolassesWaveStepHandlers[4] = {
    GUEST_CELL(Effect_CountDownTimerStep), GUEST_CELL(Effect_HoldWaveStep), GUEST_CELL(BMagic_MolassesWaveWait),
    GUEST_CELL(BMagic_MolassesWaveEnd)};
