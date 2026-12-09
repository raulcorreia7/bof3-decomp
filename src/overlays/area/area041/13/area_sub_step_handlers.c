#include "area041_13.h"

/* D_801F567C */
GuestCallback g_AreaSubStepHandlers[4] = {GUEST_CELL(Area_TintStart), GUEST_CELL(Area_TintRise),
                                          GUEST_CELL(func_801F3F68), GUEST_CELL(Area_TintDown)};
