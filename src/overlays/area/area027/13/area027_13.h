#ifndef OVERLAY_WORLD00_AREA027_13_H
#define OVERLAY_WORLD00_AREA027_13_H

/* The area027 world overlay's local declarations: the state selectors, the
 * reset sentinel and the work state handler table. Only this image includes
 * the file. */

#include "overlays/area/worlds/world00.h"

/* Reset sentinel stored to g_UIMessageRequest by the request handlers. */
#define RESET_SENTINEL 0xFFFF

/* D_801F3ABC */
extern Callback g_AreaStepHandlers[];

void func_801F33A8(void);
void func_801F37E4(void);
void func_801F394C(void);

#endif
