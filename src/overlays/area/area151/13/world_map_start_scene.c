/* area151: code that recurs in other area overlays. */
#include "area151_13.h"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_WorldMapStartScene.inc.c"
