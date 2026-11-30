#ifndef OVERLAY_ETC_COMMU02_08_H
#define OVERLAY_ETC_COMMU02_08_H

/* The etc/commu02/08 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"

extern u8 D_801457E8[][5];
/* g_EmiOverlayHeader */
extern u8 g_NameEntryPage;
/* Entries of the handler tables. */
#define COMMU02_EVENT0_STEP_COUNT       3
#define COMMU02_EVENT0_STEP0_COUNT      2
#define COMMU02_EVENT0_STEP1_COUNT      13
#define COMMU02_EVENT0_STEP1_SUB2_COUNT 3
#define COMMU02_EVENT0_STEP1_SUB3_COUNT 5
#define COMMU02_EVENT1_STEP_COUNT       3
#define COMMU02_EVENT1_STEP0_COUNT      4
#define COMMU02_EVENT1_STEP1_COUNT      9
#define COMMU02_EVENT1_STEP1_SUB0_COUNT 2
#define COMMU02_EVENT2_STEP_COUNT       3
#define COMMU02_EVENT2_STEP0_COUNT      2
#define COMMU02_EVENT2_STEP1_COUNT      5
#define COMMU02_EVENT3_STEP_COUNT       5
#define COMMU02_EVENT3_STEP1_COUNT      9
#define COMMU02_EVENT3_STEP1_SUB6_COUNT 3
#define COMMU02_EVENT3_STEP1_SUB7_COUNT 5
#define COMMU02_EVENT3_STEP2_COUNT      9
#define COMMU02_EVENT3_STEP2_SUB6_COUNT 3
#define COMMU02_EVENT3_STEP2_SUB7_COUNT 5

/* D_801DABCC */
extern Callback g_Commu02Event0StepRoutines[COMMU02_EVENT0_STEP_COUNT];
/* D_801DABD8 */
extern Callback g_Commu02Event0Step0StepRoutines[COMMU02_EVENT0_STEP0_COUNT];
/* D_801DABE0 */
extern Callback g_Commu02Event0Step1StepRoutines[COMMU02_EVENT0_STEP1_COUNT];
/* D_801DAC14 */
extern Callback g_Commu02Event0Step1Sub2StepRoutines[COMMU02_EVENT0_STEP1_SUB2_COUNT];
/* D_801DAC20 */
extern Callback g_Commu02Event0Step1Sub3StepRoutines[COMMU02_EVENT0_STEP1_SUB3_COUNT];
/* D_801DACB8 */
extern Callback g_Commu02Event1StepRoutines[COMMU02_EVENT1_STEP_COUNT];
/* D_801DACC4 */
extern Callback g_Commu02Event1Step0StepRoutines[COMMU02_EVENT1_STEP0_COUNT];
/* D_801DACD4 */
extern Callback g_Commu02Event1Step1StepRoutines[COMMU02_EVENT1_STEP1_COUNT];
/* D_801DACF8 */
extern Callback g_Commu02Event1Step1Sub0StepRoutines[COMMU02_EVENT1_STEP1_SUB0_COUNT];
/* D_801DAD68 */
extern Callback g_Commu02Event2StepRoutines[COMMU02_EVENT2_STEP_COUNT];
/* D_801DAD74 */
extern Callback g_Commu02Event2Step0StepRoutines[COMMU02_EVENT2_STEP0_COUNT];
/* D_801DAD7C */
extern Callback g_Commu02Event2Step1StepRoutines[COMMU02_EVENT2_STEP1_COUNT];
/* D_801DADEC */
extern Callback g_Commu02Event3StepRoutines[COMMU02_EVENT3_STEP_COUNT];
/* D_801DAE00 */
extern Callback g_Commu02Event3Step1StepRoutines[COMMU02_EVENT3_STEP1_COUNT];
/* D_801DAE24 */
extern Callback g_Commu02Event3Step1Sub6StepRoutines[COMMU02_EVENT3_STEP1_SUB6_COUNT];
/* D_801DAE30 */
extern Callback g_Commu02Event3Step1Sub7StepRoutines[COMMU02_EVENT3_STEP1_SUB7_COUNT];
/* D_801DAE44 */
extern Callback g_Commu02Event3Step2StepRoutines[COMMU02_EVENT3_STEP2_COUNT];
/* D_801DAE68 */
extern Callback g_Commu02Event3Step2Sub6StepRoutines[COMMU02_EVENT3_STEP2_SUB6_COUNT];
extern u8       g_MenuPortraitAtlas[];
/* g_CasinoPayoutSet */
extern u8       g_CasinoPayoutSet;
extern char     D_801D0C04[];
extern char     D_801D0C08[];
extern char     D_801D0C10[];
extern char     D_801D0C18[];
extern char     D_801D0C20[];
extern char     D_801D0C24[];
extern char     D_801D0C2C[];
extern u8       D_801D0C30[12];
extern u8       D_801D0C3C[];
extern u8       D_801DAAAC[][8][12]; /* name entry grid: pages of 8 rows by 12 cells */
extern u16      D_801DAC34[2][8];
/* The three 4-byte column labels drawn by FairyCasino_DrawColumnPanel. */
extern u8       D_801DAC54[3][4];
extern u8       D_801DAC60[];
extern u8       D_801DACA8[];
extern u8       D_801DACAC[];
extern u8       D_801DACB0[];
extern u8       D_801DACB4[];
extern u8       D_801DAD00[48][2];
extern u8       D_801DAD60[];
extern u8       D_801DAD64[];
/* The eight board layouts: up to nine digit rows each, a 9 ends the layout. */
extern u8       D_801DAD90[8][9];
/* The numbers board's four digits, a message-run base byte then the limit the
 * round picks under. */
extern u8       D_801DADD8[4][2];
/* The four board rounds: the weight the random pick compares, then the two digit
 * rows the round shows. 0xFF in the second row means the round shows one digit. */
extern u8       D_801DADE0[4][3];

/* D_801DAE74 */
extern Callback  g_Commu02Event3Step2Sub7StepRoutines[COMMU02_EVENT3_STEP2_SUB7_COUNT];
extern u8        D_801DAE88[][6];
extern const u8* D_801DB038[];
extern const u8* volatile D_801DB054;
extern u8  D_801DB058[][5];
/* g_CasinoStake */
extern s32 g_CasinoStake;

/* The overlay's scratch bytes: the Numbers row, the fairy name, and the words each category already gave. */
typedef union Commu02Scratch {
    u8 bytes[0x2C];

    struct {
        u8 picked[4 * 10]; /* ten words per category, in the order given */
        u8 count[4];
    } words;
} Commu02Scratch;

ASSERT_SIZE(Commu02Scratch, 0x2c);

/* g_Commu02Scratch */
extern Commu02Scratch g_Commu02Scratch;
extern u8             D_801DB089[];
/* The overlay's state byte the guarded step advances. */
extern s8             D_801DB093;
/* g_WordPhraseFirst */
extern u8             g_WordPhraseFirst;
/* g_WordPhraseSecond */
extern u8             g_WordPhraseSecond;
/* g_Commu02Selection */
extern u8             g_Commu02Selection;
/* g_Commu02ChoiceCursor */
extern s8             g_Commu02ChoiceCursor;
/* g_HighLowCardIndex */
extern s8             g_HighLowCardIndex;
/* g_HighLowLost */
extern s8             g_HighLowLost;
/* g_Commu02Tick */
extern u8             g_Commu02Tick;
/* g_Commu02HeaderMessage */
extern u16            g_Commu02HeaderMessage;
/* g_Commu02SavedBgm */
extern u8             g_Commu02SavedBgm;
/* g_NameEntryPosition */
extern u8             g_NameEntryPosition;
/* g_NameEntryColumn */
extern u8             g_NameEntryColumn;
/* g_NameEntryRow */
extern u8             g_NameEntryRow;
/* g_NameEntryDone */
extern u8             g_NameEntryDone;
extern u8             D_801F2944;
extern u8             D_801F2945;
extern u8             D_801F294F;

/* func_801D2794 */
void FairyCasino_DrawCardRow(s32 count, s32 shown, s32 chosen);
/* func_801D2870 */
void FairyCasino_ShuffleCards(void);
/* func_801D2AC4 */
void FairyCasino_DrawColumnPanel(s16 x, s16 y, u8 column, u8 style);

u8 Party_GetJoinedCharacter(u8);

/* func_801D2CF8 */
void FairyCasino_DrawCard(s32 x, s32 y, s32 icon);

void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
/* func_801D2E10 */
void FairyCasino_HighLowDecline(void);
/* func_801D2E60 */
void FairyCasino_DrawCellUnderline(s16 x, s16 y);
/* func_801D3184 */
void FairyCasino_DrawZennyWindow(s32 x, s32 y);

/* func_801D32A0 */
void FairyCasino_DrawValueWindow(s32 x, s32 y, u8 mode);
/* func_801D4AE0 */
void FairyCasino_DrawGuessRecord(s16 x, s16 y, u8 flag);
/* func_801D4EA4 */
void FairyCasino_DrawGuessTiles(s16 left, s16 top, u8 icon_row, u8 raised);
/* func_801D4F88 */
void FairyCasino_DrawAnswerTiles(s32 x, s32 y, s32 show_values);
/* Fairy_RollWordIndex */
/* func_801D5AD0 */
s32  Fairy_RollWordIndex(s32 limit);
/* func_801D5B2C */
void Fairy_DrawWordPhrase(void);
/* func_801D7EA0 */
u8   Fairy_FindActiveJob(u8);
/* func_801D8058 */
void Fairy_DrawFairyCountBar(s32 left, s32 top);
/* func_801DA114 */
s8   Fairy_UpdateNameEntry();
/* func_801DA8E8 */
void Fairy_ApplyFairyName(void);
/* func_801D830C */
void Fairy_DrawFairyBox(s32 x, s32 y, u8 fairy_id, u8 mode);
/* The area text bank indexes of the tables the fairy name halves come from. */
#define FAIRY_NAME_FIRST_HALF_INDEX  496
#define FAIRY_NAME_SECOND_HALF_INDEX 560
/* func_801D8968 */
void Fairy_GenerateName(void);
/* func_801D90D8 */
void Fairy_DrawMemberWindow(s32 x, s32 y, s32 character, s32 frame_mode);
/* func_801D9348 */
void Fairy_DrawCursorFrame(u16 x, u16 y, s32 color, s32 frame_mode);
/* func_801D94D0 */
void Fairy_DrawNameGrid(s32 page, s32 left, s32 top, s32 cursor_col, s32 cursor_row);
/* func_801D97C8 */
void Fairy_DrawStatLegend(s32 unused, s32 x, s32 y);
/* func_801D9B80 */
void Fairy_DrawWindowFrame(s32 x, s32 y, s32 width, s32 height);
/* func_801DA7A4 */
void Fairy_ApplyMemberName(void);

/* Stop the current selection BGM and request the scene cue once the scene is free, then play it when
 * the overlay is ready and step the scene event. A statement macro: the member declares s32 bgm_offset
 * and u8* step. */
#define COMMU02_START_SCENE_BGM()                                                              \
    if (D_801F294D == 0) {                                                                     \
        if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {                                        \
            bgm_offset = g_SndBGMId * 4;                                                       \
            SND_SeqStop(g_SelectionSepSlots[bgm_offset], g_SelectionSepSlots[bgm_offset + 1]); \
            SND_BGMRequest(g_Commu02SavedBgm);                                                 \
            D_801F294D += 1;                                                                   \
        }                                                                                      \
    } else if (EMI_IsReady() != 0) {                                                           \
        SND_BGMPlay(g_Commu02SavedBgm, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);          \
        step  = &g_SceneEventState.step;                                                       \
        *step = *step + 1;                                                                     \
    }

/* func_801D4910 */
void FairyCasino_DrawRecordFrame(s32 x, s32 y);
/* func_801D8058 */
void Fairy_DrawFairyCountBar(s32 left, s32 top);
/* func_801D2908 */
void FairyCasino_DrawColumnPanels(s16 x, s16 y, u8 mode);
/* func_801D851C */
void Fairy_DrawStatBar(s16 x, s16 y, s32 width, u8 index);
void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);

#endif
