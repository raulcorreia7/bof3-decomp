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
/* D_801D0C08 */
extern u8                 g_MenuCurrentValueFormat[];
/* D_801D0C10 */
extern u8                 g_MenuMaxValueFormat[];
extern u8                 D_801D3F58[MASTER_MENU_SPRITE_BANK_SIZE];
extern u8                 D_801D3FE8[MASTER_MENU_SPRITE_090_SIZE];
extern u8                 D_801D4014[MASTER_MENU_SPRITE_0BC_SIZE];
extern u8                 D_801D4020[MASTER_MENU_SPRITE_0C8_SIZE];
/* D_801D4044 */
extern u8                 g_MenuLabelAgility[MASTER_MENU_LABEL_SIZE];
/* D_801D4048 */
extern char               g_MenuLabelPoison[MASTER_MENU_LABEL_LONG_SIZE]; /* "Pois" */
/* D_801D4050 */
extern char               g_MenuLabelConfusion[MASTER_MENU_LABEL_LONG_SIZE]; /* "Conf" */
/* D_801D4058 */
extern MenuPortraitSprite g_MenuPortraitAtlas[MASTER_MENU_ATLAS_COUNT];
/* D_801D4088 */
extern MasterSkill        g_MenuMasterSkills[MASTER_COUNT][MASTER_SKILL_COUNT];
/* D_801D4154 */
extern MasterStats        g_MenuMasterStats[MASTER_COUNT];
extern u8                 D_801D41BA;
extern u8                 D_801D41BB;
/* D_801D41BC */
extern s16                g_MenuMasterMessageIds[MASTER_MENU_MESSAGE_ID_COUNT];
/* D_801D4204 */
extern Callback           g_MasterOfferStepRoutines[SISYOU_SUB2_HANDLER_COUNT];
/* D_801D421C */
extern Callback           g_MasterEnrollStepRoutines[SISYOU_SUB3_HANDLER_COUNT];
/* D_801D4240 */
extern Callback           g_MasterQuitStepRoutines[SISYOU_SUB4_HANDLER_COUNT];
/* D_801D4264 */
extern Callback           g_MasterLessonStepRoutines[SISYOU_SUB5_HANDLER_COUNT];
/* D_801D4270 */
extern u8                 g_MenuMasterActorModes[MASTER_ACTOR_MODE_COUNT];
extern u8                 g_MenuMasterBannerLock;
extern u8                 g_MenuMasterStep;
extern u8                 g_MenuMasterSubStep;
extern u8                 g_MenuMasterPanelLock;
extern u8                 D_801D4288;
extern u8                 g_MenuMasterScrollOffset;
extern u8                 g_MenuMasterCursor;
extern Callback           g_MasterMenuStepRoutines[MASTER_MENU_STEP_COUNT];
extern Callback           g_MasterGreetingStepRoutines[MASTER_MENU_SUBSTEP_COUNT];

/* Functions, in address order. */
void Menu_ResetMasterPanel(void);
/* func_801D0C48 */
void Master_PartyListOpen(void);
/* func_801D0C88 */
void Master_PartyListSlideIn(void);
void func_801D0DD4(s32 message_id, s32 confirm);
void func_801D10AC(u32 message_id);
void Menu_DrawMasterPartyRow(u16 x, u16 y, u8 entry, u8 icon);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
void Menu_DrawPortrait(u16 x, u16 y, u8 sprite_id, u8 shade);
void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
#ifndef MENU_STAT_PANEL_DEFINITION
/* sig-kept: the retail callers pass the panel position as words; the definition narrows it to s16. */
#define Menu_DrawStatPanel ((void (*)(s32, s32, u8))Menu_DrawStatPanel)
#endif
void Menu_UpdateMaster(void);
/* func_801D2614 */
void Master_Start(void);
/* func_801D2688 */
void Master_RunGreeting(void);
/* func_801D26C4 */
void Master_GreetingStart(void);
/* func_801D2738 */
void Master_GreetingEnd(void);
/* func_801D278C */
void Master_RunOffer(void);
void Master_StartOffer(void);
/* func_801D282C */
void Master_WaitOfferReply(void);
/* func_801D28B0 */
void Master_TestAllEnrolled(void);
/* func_801D29C8 */
void Master_WaitAllEnrolledReply(void);
/* func_801D2A4C */
void Master_TestPupils(void);
void Master_StartFarewell(void);
/* func_801D2BE8 */
void Master_RunEnroll(void);
/* func_801D2C24 */
void Master_PickApprentice(void);
/* func_801D2C64 */
void Master_ConfirmEnroll(void);
/* func_801D2CA4 */
void Master_Enroll(void);
/* func_801D30C4 */
void Master_WaitEnrollReply(void);
/* func_801D3148 */
void Master_NextEnroll(void);
/* func_801D3258 */
void Master_WaitEnrollMessage(void);
/* func_801D32D4 */
void Master_RunQuit(void);
/* func_801D3350 */
void Master_ConfirmQuit(void);
/* func_801D3390 */
void Master_Quit(void);
/* func_801D3714 */
void Master_WaitQuitReply(void);
/* func_801D3798 */
void Master_NextQuit(void);
/* func_801D38A8 */
void Master_WaitQuitMessage(void);
/* func_801D3924 */
void Master_RunLesson(void);
/* func_801D3960 */
void Master_LessonStart(void);
void func_801D39CC(u32 entry);
/* func_801D3A24 */
void Master_LessonGrant(void);
/* func_801D3E70 */
void Master_LessonNext(void);
void Menu_ApplyMasterMode(void);
void Menu_DrawSelectionBox(s32 x, s32 y, s32 width, s32 height, u8 color, u8 mask);

/* The caller passes the state pointer so its saved register matches the original. */
static inline void MasterMenuRequestMasterMessage(u8* state, s32 offset) {
    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + offset));
    *state = GAME_REQUEST_MESSAGE;
    g_MenuMasterSubStep++;
}

/* Request the active master's panel message once, then latch the UI state. */
static inline void MasterMenuRunActivePanelMessage(u8* state) {
    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
    *state           = GAME_REQUEST_MESSAGE;
    g_MenuMasterStep = MASTER_STEP_APPLY_MODE;
}

#endif
