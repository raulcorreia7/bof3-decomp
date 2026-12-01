#ifndef OVERLAY_ETC_SISYOU_00_H
#define OVERLAY_ETC_SISYOU_00_H

/* The master and skill menu overlay's local declarations. */

#include "game/character.h"
#include "battle/records.h"
#include "shared/etc.h"
#include <stdio.h>

#define MASTER_MENU_OVERLAY_HEADER_SIZE 0x18
#define MASTER_MENU_FMT_A_SIZE          4
#define MASTER_MENU_FMT_BC_SIZE         8
#define MASTER_MENU_ATLAS_COUNT         12
#define MASTER_SKILL_SIZE               2
#define MASTER_MENU_SPRITE_BANK_SIZE    0x90
#define MASTER_MENU_SPRITE_090_SIZE     0x2C
#define MASTER_MENU_SPRITE_0BC_SIZE     0x0C
#define MASTER_MENU_SPRITE_0C8_SIZE     0x18
#define MASTER_MENU_LABEL_SIZE          4
#define MASTER_MENU_LABEL_LONG_SIZE     8
#define MASTER_MENU_MESSAGE_ID_COUNT    18

/* The messages of one master, as offsets from the master's entry of g_MenuMasterMessageIds. */
enum MasterMessage {
    MASTER_MESSAGE_GREETING = 0,
    MASTER_MESSAGE_FAREWELL = 4,
    MASTER_MESSAGE_OFFER,
    MASTER_MESSAGE_OFFER_REPLY,
    MASTER_MESSAGE_ALL_ENROLLED,
    MASTER_MESSAGE_ALL_ENROLLED_QUERY,
    MASTER_MESSAGE_NO_PUPILS,
    MASTER_MESSAGE_ENROLLED,
    MASTER_MESSAGE_ENROLLED_MORE_QUERY,
    MASTER_MESSAGE_DISMISSED,
    MASTER_MESSAGE_DISMISSED_MORE_QUERY,
    MASTER_MESSAGE_SKILL_LEARNED,
    /* The party-list captions and the yes/no prompt the panel drawers show. */
    MASTER_MESSAGE_PICK_APPRENTICE = 0xF, /* "Who shall apprentice?" */
    MASTER_MESSAGE_PICK_QUITTER,          /* "Who wants to quit?" */
    MASTER_MESSAGE_CONFIRM,               /* "Is this OK? Yes No" */
};

/* The absolute message Deis answers with while the party cannot meet her yet. */
#define MASTER_MESSAGE_DEIS_UNAVAILABLE 0x2E
#define MASTER_MENU_STEP_COUNT          7
#define MASTER_MENU_SUBSTEP_COUNT       2
#define SISYOU_SUB2_HANDLER_COUNT       6
#define SISYOU_SUB3_HANDLER_COUNT       9
#define SISYOU_SUB4_HANDLER_COUNT       9
#define SISYOU_SUB5_HANDLER_COUNT       3
#define MASTER_ACTOR_MODE_COUNT         20
#define MASTER_MENU_STATE_COUNT         4

/* The party screen layout, in pixels. */
#define MASTER_MENU_ROW_X               17
#define MASTER_MENU_ROW_TOP             62
#define MASTER_MENU_ROW_PITCH           54
#define MASTER_MENU_STAT_PANEL_X        137
#define MASTER_MENU_SELECT_WIDTH        272
#define MASTER_MENU_SELECT_HEIGHT       52
#define MASTER_MENU_FRAME_X             20
#define MASTER_MENU_FRAME_Y             16
#define MASTER_MENU_FRAME_WIDTH         280
#define MASTER_MENU_FRAME_HEIGHT        19
#define MASTER_MENU_TEXT_X              27
#define MASTER_MENU_TEXT_Y              19

/* The payload prologue. */
typedef struct MasterMenuOverlayHeader {
    OverlayHeader overlay;                        /* 0x00; module id 0x1F */
    char          fmt_a[MASTER_MENU_FMT_A_SIZE];  /* 0x04 "%3d" */
    char          fmt_b[MASTER_MENU_FMT_BC_SIZE]; /* 0x08 "%3d/   " */
    char          fmt_c[MASTER_MENU_FMT_BC_SIZE]; /* 0x10 "   /%3d" */
} MasterMenuOverlayHeader;

ASSERT_SIZE(MasterMenuOverlayHeader, MASTER_MENU_OVERLAY_HEADER_SIZE);

/* Master skill record: one level and the ability it teaches. */
typedef struct MasterSkill {
    u8 level;
    u8 ability;
} MasterSkill;

/* The empty slot: MASTER_SKILL_EMPTY as a pair. */
#define MASTER_SKILL_NONE {99, 0xFF}

ASSERT_OFFSET(MasterSkill, ability, 0x01);
ASSERT_SIZE(MasterSkill, MASTER_SKILL_SIZE);

/* Retail addresses. */

/* Data, in address order. */
extern u8                 D_801D0C04[];
extern u8                 g_MenuCurrentValueFormat[];
extern u8                 g_MenuMaxValueFormat[];
extern u8                 D_801D3F58[MASTER_MENU_SPRITE_BANK_SIZE];
extern u8                 D_801D3FE8[MASTER_MENU_SPRITE_090_SIZE];
extern u8                 D_801D4014[MASTER_MENU_SPRITE_0BC_SIZE];
extern u8                 D_801D4020[MASTER_MENU_SPRITE_0C8_SIZE];
extern u8                 g_MenuLabelAgility[MASTER_MENU_LABEL_SIZE];
extern char               g_MenuLabelPoison[MASTER_MENU_LABEL_LONG_SIZE];    /* "Pois" */
extern char               g_MenuLabelConfusion[MASTER_MENU_LABEL_LONG_SIZE]; /* "Conf" */
extern MenuPortraitSprite g_MenuPortraitAtlas[MASTER_MENU_ATLAS_COUNT];
extern MasterSkill        g_MenuMasterSkills[MASTER_COUNT][MASTER_SKILL_COUNT];
extern MasterStats        g_MenuMasterStats[MASTER_COUNT];
extern u8                 D_801D41BA;
extern u8                 D_801D41BB;
extern s16                g_MenuMasterMessageIds[MASTER_MENU_MESSAGE_ID_COUNT];
extern Callback           g_MasterOfferStepHandlers[SISYOU_SUB2_HANDLER_COUNT];
extern Callback           g_MasterEnrollStepHandlers[SISYOU_SUB3_HANDLER_COUNT];
extern Callback           g_MasterQuitStepHandlers[SISYOU_SUB4_HANDLER_COUNT];
extern Callback           g_MasterLessonStepHandlers[SISYOU_SUB5_HANDLER_COUNT];
extern u8                 g_MenuMasterActorModes[MASTER_ACTOR_MODE_COUNT];
extern u8                 g_MenuMasterBannerLock;
extern u8                 g_MenuMasterStep;
extern u8                 g_MenuMasterSubStep;
extern u8                 g_MenuMasterPanelLock;
extern u8                 D_801D4288;
extern u8                 g_MenuMasterScrollOffset;
extern u8                 g_MenuMasterCursor;
extern Callback           g_MasterMenuStepHandlers[MASTER_MENU_STEP_COUNT];
extern Callback           g_MasterGreetingStepHandlers[MASTER_MENU_SUBSTEP_COUNT];

void Master_PartyListOpen(void);
void Master_PartyListSlideIn(void);
void func_801D0DD4(s32 message_id, s32 confirm);
void func_801D10AC(u32 message_id);
void Menu_DrawMasterPartyRow(u16 x, u16 y, u8 entry, u8 icon);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
#ifndef MENU_STAT_PANEL_DEFINITION
/* sig-kept: the retail callers pass the panel position as words; the definition narrows it to s16. */
#define Menu_DrawStatPanel ((void (*)(s32, s32, u8))Menu_DrawStatPanel)
#endif
void Master_Start(void);
void Master_RunGreeting(void);
void Master_GreetingStart(void);
void Master_GreetingEnd(void);
void Master_RunOffer(void);
void Master_StartOffer(void);
void Master_WaitOfferReply(void);
void Master_TestAllEnrolled(void);
void Master_WaitAllEnrolledReply(void);
void Master_TestPupils(void);
void Master_StartFarewell(void);
void Master_RunEnroll(void);
void Master_PickApprentice(void);
void Master_ConfirmEnroll(void);
void Master_Enroll(void);
void Master_WaitEnrollReply(void);
void Master_NextEnroll(void);
void Master_WaitEnrollMessage(void);
void Master_RunQuit(void);
void Master_ConfirmQuit(void);
void Master_Quit(void);
void Master_WaitQuitReply(void);
void Master_NextQuit(void);
void Master_WaitQuitMessage(void);
void Master_RunLesson(void);
void Master_LessonStart(void);
void Master_LessonGrant(void);
void Master_LessonNext(void);
void Menu_ApplyMasterMode(void);
void Menu_DrawSelectionBox(s32 x, s32 y, s32 width, s32 height, u8 color, u8 mask);

#endif
