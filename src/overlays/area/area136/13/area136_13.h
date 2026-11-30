#ifndef OVERLAY_WORLD03_AREA136_13_H
#define OVERLAY_WORLD03_AREA136_13_H

/* The world03/area136/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "scenario/party.h"

/* The per-scene y limit bytes the walk step reads, in 16.16 units. */
/* The field step bytes the palette path tests. */
/* The request value blob the selection handlers index. */
/* The request value tables indexed by the selection byte. */
/* D_801F43F8 */
extern u16 g_AreaAnswerScriptMessages[];

extern u16 D_801F43FC[];
extern u8  D_801F4400[];
/* The world slot counter and its active-step byte. */
/* The request selector and the bytes the cancel path sets. */
/* The area type byte the request selector reads. */
extern u8  D_801FD288;

/* The map marker the room layout steps draw. */

#endif
