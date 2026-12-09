#ifndef OVERLAY_WORLD04_AREA154_13_H
#define OVERLAY_WORLD04_AREA154_13_H

/* The world04/area154/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA_SELECTION_FIRST  D_801F31D0
/* FAKE: retail folds &D_801F31D0[1] to symbol D_801F31D1; adding + 1 in C grows func_801F2C04. */
#define AREA_SELECTION_SECOND (FAKE(D_801F31D1) PORT(D_801F31D0 + 1))

extern u8 D_801F31D0[];
FAKE_ALIAS_DECL(u8 D_801F31D1[]);
#endif
