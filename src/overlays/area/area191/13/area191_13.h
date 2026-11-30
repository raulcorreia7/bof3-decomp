#ifndef OVERLAY_WORLD04_AREA191_13_H
#define OVERLAY_WORLD04_AREA191_13_H

/* The world04/area191/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The scenario state byte and its flag word. */

/* The game-overlay state bytes the request paths write. */
/* The scratchpad work row. */
/* The state dispatch table in the trailing payload. */
/* D_801F3C54 */
extern u8 g_AreaDesertCampTintModeRoutines[];
/* The selection record and its two step tables. */
extern u8 D_801F41D0[];
extern u8 D_801F41D1[];

/* func_801F37AC: the table of character ids has five entries; each message table
 * holds a row of nine entries per character, one per area column 0 to 8. */
#define CAMP_MESSAGE_CHARACTER_COUNT 5
#define CAMP_MESSAGE_ROW_SIZE        9
#define CAMP_MESSAGE_AREA_LAST       (CAMP_MESSAGE_ROW_SIZE - 1)
extern u8 D_801F41E8[];
extern u8 D_801F4218[];

/* The five character ids, the per-area row offsets and the two result rows
 * func_801F37AC picks between. */
extern u8 D_801F4248[];
extern u8 D_801F4250[];

/* The area counter and the area flag store the selection pass reads. */

extern u8  D_801F4260[];
/* The neighbour tables the cell lookup reads. */
extern u8  D_801F4290[];
/* The spawn-row table the selection pass walks, one row set per mode. */
extern u8* D_801F43D8[];

/* The published field work row and the state byte the reset writes. */

/* The draw pass this image's entry runs. */

/* Starts scene event 0x35 when the actor stands on an 0xA6 cell. */
/* func_801F3658 */
u8   Area_DesertCampFirstStartEntryEvent35(s32 x, s32 y);
/* The camp message the selection row picks. */
/* func_801F3924 */
u16  Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode);
void func_801F39AC(void);
void func_801F3AB0(void);

#endif
