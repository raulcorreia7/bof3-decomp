#include "battle_03.h"

/* Overlay head .data, 0x801D0C64..0x801D0CA0: the icon CLUT row, the
 * format strings and the five-entry panel table. */

/* In-overlay dispatch targets (split assembly units). */

/* D_801D0C64 */
BattleIconPalette g_BattleIconPalette = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08,
};

char D_801D0C6C[4] = "/";

char D_801D0C70[] = ":";

char D_801D0C74[] = "%4d";

s8 D_801D0C78[] = "%3d";

/* D_801D0C7C */
DamageSpread g_BattleDamageSpread = {
    {50, 50, 50, 50, 60, 60, 60, 70},
};

/* 0x801D0C84 */
/* D_801D0C84 */
StepHandlers5 g_BattleEvents = {
    GUEST_CELL(Battle_DoNothing_801DE690),
    GUEST_CELL(func_801DE698),
    GUEST_CELL(func_801DE754),
    GUEST_CELL(Battle_DoNothing_801DE690),
    GUEST_CELL(Battle_DoNothing_801DE7FC),
};

/* D_801D0C98 */
u8 s_BattleSEIds[8] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00,
};
