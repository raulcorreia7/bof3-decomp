#ifndef OVERLAY_AREA_ACTION_H
#define OVERLAY_AREA_ACTION_H

#include "types.h"

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_AREA_ACTION_H_LOCAL)
#define OVERLAY_AREA_ACTION_H_LOCAL

void AreaAction_Run(s32 step_index);
void AreaAction_RunSteps(void);
void AreaAction_RollStep(void);
void AreaAction_FindSmall(void);
void AreaAction_FindLarge(void);
void AreaAction_End(void);
void AreaAction_WaitMessage(void);
void AreaAction_RunReact(void);
void AreaAction_React(void);
void AreaAction_None(void);
void AreaAction_RunAltSteps(void);
void AreaAction_RollAltStep(void);
void AreaAction_None_801AD69C(void);
void AreaAction_RunFadeSteps(void);
void AreaAction_RollFade(void);
void AreaAction_ShowFind(void);
void AreaAction_WaitMessageFade(void);
void AreaAction_Fade(void);

#endif
