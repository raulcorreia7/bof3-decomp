#include "area099_13.h"

/* D_801F4988 */
GuestCallback g_AreaRiseHandlers[2] = {GUEST_CELL(Area_RiseStart), GUEST_CELL(Area_RiseStep)};

s8 D_801F4990[16] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F49A0 */
GuestCallback g_AreaHopHandlers[2] = {GUEST_CELL(Area_HopStart), GUEST_CELL(Area_HopStep)};
