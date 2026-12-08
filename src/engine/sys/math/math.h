#ifndef OVERLAY_SYS_MATH_H
#define OVERLAY_SYS_MATH_H

#include "types.h"
#include "psx/psyq.h"
#include "common/geometry.h"

/* func_8014C47C */
typedef struct PanelSortItem PanelSortItem;
void                         MATH_SwapVectors(PanelSortItem* a, PanelSortItem* b);
/* func_801AFF64 */
void                         MATH_SetIdentity(MATRIX* matrix);

#endif
