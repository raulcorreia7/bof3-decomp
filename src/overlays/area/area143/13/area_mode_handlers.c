#include "area143_13.h"

/* D_801F4308 */
GuestCallback g_AreaModeHandlers[3] = {GUEST_CELL(Area_SparksStart), GUEST_CELL(Area_SparksPour),
                                       GUEST_CELL(Area_SparksEnd)};
/* D_801F4314 */
GuestCallback g_AreaStepHandlers[3] = {GUEST_CELL(func_801F3230), GUEST_CELL(func_801F3278), GUEST_CELL(func_801F3304)};
