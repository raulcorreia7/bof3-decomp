#ifndef OVERLAY_WORLD02_AREA091_13_H
#define OVERLAY_WORLD02_AREA091_13_H

/* The world02/area091/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* D_801F3B44 */
extern GuestCallback g_AreaSubStepHandlers[];

/* The spiral's signed rotation step of each of the three rings. */
extern s8 D_801F3BA4[];

void Area_AnswerMasterFlowerJewel(void);
void Area_AnswerMasterSubStep3(void);
void Area_AnswerMasterSubStep5(void);
void Area_AnswerMasterFarewell(void);
void Area_AnswerMasterFarewell_801F2D28(void);
void func_801F2DB0(void);
void func_801F2E6C(void);
void func_801F312C(void);
void func_801F3228(void);
void func_801F3318(void);
void func_801F3504(void);
void Area_RunSubStep(void);

#endif
