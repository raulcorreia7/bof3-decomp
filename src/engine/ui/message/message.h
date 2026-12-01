#ifndef OVERLAY_UI_MESSAGE_H
#define OVERLAY_UI_MESSAGE_H

#include "types.h"

/* The area functions the resident tables and the area images call. */
void UI_MessageRunArea(void);
void UI_MessageStartArea(s32 message_index);
void UI_MessageRequest(s32 request_id);
u8*  UI_MessageGetText(u32 resource_id);
void UI_MessageSetVariable(u8 slot, u8 length, const u8* text);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_UI_MESSAGE_H_LOCAL)
#define OVERLAY_UI_MESSAGE_H_LOCAL

extern void UI_MessageDispatchState(void);
void        UI_MessageRunScript(void);
void        UI_MessageDispatchAnswerStep(void);
void        UI_MessageRestartRequest(void);
void        UI_MessageStartRequest(void);
void        UI_MessageDispatchChoiceMode(void);
void        UI_MessageDispatchStep(void);

void UI_MessageDrawTextRows(void);

#endif
