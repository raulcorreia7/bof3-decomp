#ifndef OVERLAY_WORLD01_AREA057_13_H
#define OVERLAY_WORLD01_AREA057_13_H

#include "area/map.h"

/* The world01/area057/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

extern u8 D_801F4B08[];
extern u8 D_801F4B10[];

void Area_ClaimPartySlot0Type2(void);
void Area_ClaimPartySlot0Type4(void);
void Area_PauseBGM(void);
void Area_ResumeBGM(void);
void UI_MessageAnswerSetFromAnswerMessages(void);

#endif
