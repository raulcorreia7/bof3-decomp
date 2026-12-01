#ifndef OVERLAY_UI_MENU_H
#define OVERLAY_UI_MENU_H

#include "types.h"
void UI_PanelUpdateTasks(void);
u8   UI_PanelOpenTask(u8 panel_index, u8 step_index);
void UI_PanelClear(void);
void UI_PanelResetTasks(void);
void UI_CursorDraw(u16 x, u16 y, s32 unused);

void UI_CursorDrawPanel(void);
void UI_PanelSlideLeft(void);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_UI_MENU_H_LOCAL)
#define OVERLAY_UI_MENU_H_LOCAL

void        UI_WindowWaitEffect(u8 wait_steps);
void        UI_PanelSetPosX(void);
void        UI_PanelOpenMaster(void);
void        UI_MessageUpdatePanel(void);
void        UI_MessageUpdateWindow(void);
void        UI_MessageOpenPanel(void);
void        UI_MessageGrowPanel(void);
void        UI_MessageDrawPanel(void);
void        UI_MessageShrinkPanel(void);
void        UI_PanelClose(void);
void        UI_MessageUpdateChoicePanel(void);
void        UI_MessageOpenChoicePanel(void);
void        UI_MessageDrawChoicePanel(void);
void        UI_MessageReleasePanel(void);
void        UI_MessageUpdatePresetPanel(void);
void        UI_MessageOpenPresetPanel(void);
void        UI_MessageDrawPresetPanel(void);
extern void UI_MessageDrawPresetRows(void);
extern void UI_MessageDrawPresetCursor(void);
extern void UI_MessageDrawChoiceCursor(void);
void        UI_MessageLayoutChoicePanel(void);
void        UI_PanelStepIdle(void);
void        UI_PanelRunMenu(void);
void        UI_PanelSlideOutMenu(void);
void        UI_PanelSlideInMenu(void);
void        UI_PanelRunOption(void);
void        UI_PanelSlideOutOption(void);
void        UI_PanelRunAction(void);
void        UI_PanelSlideOutMenu_801997EC(void);
void        UI_PanelRunTask(void);
void        UI_PanelSlideOutTask(void);
void        UI_PanelSlideInTaskTop(void);
void        UI_PanelSlideInTaskLow(void);

#endif
