#ifndef OVERLAY_ETC_COMMU01_07_H
#define OVERLAY_ETC_COMMU01_07_H

/* The etc/commu01/07 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"
#include <stdio.h>

/* Entries of the handler tables. */
#define COMMU01_STEP_COUNT       3
#define COMMU01_STEP2_COUNT      3
#define COMMU01_STEP2_SUB1_COUNT 6

/* Where the cell cursor stands: on the idle fairies, in the room grid or on the job types. */
enum {
    FAIRY_CURSOR_IDLE,
    FAIRY_CURSOR_ROOMS,
    FAIRY_CURSOR_JOBS,
};

/* The cell frames the cell outline draws. */
#define COMMU_CELL_FRAME_COUNT 9

/* A cell frame's three screen points, each x then y. */
typedef struct CommuCellFrame {
    u16 points[3][2];
} CommuCellFrame;

ASSERT_OFFSET(CommuCellFrame, points, 0x00);
ASSERT_SIZE(CommuCellFrame, 0xC);

/* A piece of the fairy screens: the texture position and size, then the palette column and row. */
typedef struct FairyPiece {
    UvRect uv;
    u8     clut_x;
    u8     clut_y;
} FairyPiece;

ASSERT_OFFSET(FairyPiece, clut_x, 0x4);
ASSERT_SIZE(FairyPiece, 0x6);

/* The caption rows of g_FairyMenuText the room type list takes before the option lists. */
#define FAIRY_TYPE_LIST_ROWS 10

/* A commu type's entry rows: the name run its first row reads and how many rows it has. */
typedef struct CommuTypeRows {
    u8 first;
    u8 count;
} CommuTypeRows;

ASSERT_OFFSET(CommuTypeRows, first, 0x0);
ASSERT_OFFSET(CommuTypeRows, count, 0x1);
ASSERT_SIZE(CommuTypeRows, 0x2);

extern s8             D_801455C2;
extern u8             D_801455C4;
/* The commu request slot run's byte columns: the type grid line, the cursor box
 * row and the byte the commit clears, each at the run's eight-byte row stride. */
extern u8             D_801457A9[][8];
extern u8             D_801457AA[][8];
extern u8             D_801457AB[][8];
extern u8             g_FairyChannelColors[12];
extern char           D_801D0C10[];
extern char           D_801D0C14[];
extern u16            D_801D0C18[9];
extern u16            g_FairyRoomMessages[];
extern u16            g_FairyListMessages[10];
extern Callback       g_Commu01StepHandlers[COMMU01_STEP_COUNT];
extern Callback       g_Commu01Step2StepHandlers[COMMU01_STEP2_COUNT];
extern Callback       g_Commu01MoveStepHandlers[];
extern Callback       g_Commu01Step2Sub1StepHandlers[COMMU01_STEP2_SUB1_COUNT];
extern u8             g_FairyListOptionTypes[12];
extern u16            g_FairyOptionMessages[4];
extern u8             g_FairyOptionLines[12][2];
extern u8             g_FairyBlinkChannels[];
/* The separator text of the overview. */
extern u8             D_801D4C30[];
extern u8             g_FairyRoomIcons[];
extern CommuCellFrame g_FairyCellFrames[COMMU_CELL_FRAME_COUNT];
extern u8             g_FairyIconCluts[];
extern FairyPiece     g_FairyPieces[];
extern u8             g_FairyMenuText[][8];
extern CommuTypeRows  g_FairyOptionRows[];
extern u16            g_FairyJobMessages[];
extern Vec2U16        g_FairyJobSlots[];
extern u8             g_FairyCursorColumn;
extern u8             g_FairyCursorGridRow;
extern u8             g_FairyCursorZone;
extern u8             g_FairySavedCursorColumn;
extern u8             g_FairySavedCursorGridRow;
extern u8             g_FairySavedCursorZone;
extern u16            g_FairyMessage;
extern u8             g_FairyReturnStep;
extern u16            g_FairyReturnMessage;
extern u8             g_FairyConfirmChoice;
extern u8             D_801D4E1C;
extern u8             D_801D4E20;
extern u8             g_FairyJobOrdinal;
extern u8             D_801D4E28;
extern u8             D_801D4E2C;
extern u8             D_801D4E30;
extern u8             D_801F286D[];

/* The battle counter that follows the scene event's selection byte; retail loads
 * it off the selection pointer the commu request walks. */
#define COMMU_REQUEST_ANCHOR(rec) (*(u32*)((rec) + 0x73F))

void Fairy_Commu01ConfirmRoom(void);
void Fairy_Commu01DispatchMode(void);
void Fairy_Commu01DispatchMove(void);
void Fairy_Commu01DispatchRoom(void);
void Fairy_Commu01PickCell(void);
void Fairy_Commu01PickJob(void);
void Fairy_Commu01PickRoomJob(void);
void Fairy_Commu01PickRoomLine(void);
void Fairy_Commu01PickRoomPair(void);
void Fairy_Commu01PickRoomTarget(void);
void Fairy_Commu01PickRoomType(void);
void Fairy_Commu01PickTarget(void);
void Fairy_Commu01Start(void);

#endif
