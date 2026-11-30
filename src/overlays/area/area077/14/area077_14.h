#ifndef OVERLAY_WORLD02_AREA077_14_H
#define OVERLAY_WORLD02_AREA077_14_H

/* The world02/area077/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#include "area/effects.h"

#define AREA_SPIN_RADIUS     32
#define AREA_SPIN_PITCH      RANDOM_MASK(0x3FF)
#define AREA_SPIN_SCALE_MASK 0xf
#define AREA_SPIN_SCALE_BASE 1
#define AREA_SPIN_FADE       0
/* The spin quad's sprite word: Area_ApplyTileToQuad reads tile 0x33 in selector 2's
 * table A, the 0x80 neutral colour byte and clut row 0x1E4. */
#define AREA_SPIN_QUAD_WORD  ((0x2180u << 16) | 0x0133u)

/* The four corner vectors RotTransPers4 projects; g_ScratchPadVectors forwards. */
extern s16      D_800E4800;
extern u16      D_800E5500;
extern u8       D_800E5502;
/* Main-RAM flag bank whose bit 0x2C gates the trigger search, and the scene mode byte
 * the trigger records are matched against. */
extern u8       D_80144EB8[];
extern WorldPos D_80146954;

/* One 0x34-byte slot of Area077TrailWork.slots: the trail centre, its two
 * ribbon edges and the rotation angle. */
typedef struct AreaSlot {
    Vec3S32 pos;      /* 0x00 - the trail centre */
    s32     unk_0C;   /* 0x0C */
    VECTOR  edges[2]; /* 0x10, 0x20 - the ribbon's two edges */
    u16     angle;    /* 0x30 */
    u16     pad_32;   /* 0x32 */
} AreaSlot;

ASSERT_SIZE(AreaSlot, 0x34);

#define AREA_SLOT_COUNT 64

/* The trail and scatter tasks' tables: the trail's 64 slots (0xD00 bytes), then the scatter task's 32 spin triangles. */
typedef struct Area077TrailWork {
    AreaSlot   slots[AREA_SLOT_COUNT]; /* 0x000 */
    u8         pad_D00[4];
    SpinEffect spins[32]; /* 0xD04 */
} Area077TrailWork;

ASSERT_OFFSET(Area077TrailWork, spins, 0xD04);

/* The area work memory (AREA_WORK) of this overlay. The trace task (dispatch table at D_801F6250) and the trail task (at
 * D_801F6250 + 0x10) are separate tasks that each clear their table from offset 0 when they start, so they share the
 * bytes; the scatter task's spins sit past the slots and overlap neither table. */
typedef union Area077Work {
    Pos2             trace[72]; /* 0x000 the trace points, 72 as drawn (4 bytes each) */
    Area077TrailWork trail;
} Area077Work;

#define AREA077_WORK MEM_PTR(Area077Work, AREA_WORK)

extern u8  D_801F6250[];
extern u8  D_801F6278[];
extern u8  D_801F627D[];
extern u8  D_801F6298[];
extern u8  D_801F62A0[];
/* The two sprite tables the step draws index by the timer's low two bits. */
extern s32 D_801F62CC[];
extern s32 D_801F62DC[];
extern u8  D_801F62EC[];
/* The two 4-byte trigger records, one byte view per field so each read keeps its
 * own address pair: the cell x and y, the scene mode byte and the flag id to toggle. */
extern u8  D_801F6B14[];
extern u8  D_801F6B15[];
extern u8  D_801F6B16[];
extern u8  D_801F6B17[];
/* D_801F6B1C */
extern u16 g_AreaAnswerMessages[];
extern u8  D_801F6B28[];
extern u8  D_801F6B30[];
extern u8  D_801F6B38[];
extern u8  D_801F6B40[];
extern u8  D_801F6B48[];
extern u8  D_801F6B50[];
extern u8  D_801F6B58[];
/* The twelve signed offset pairs the script row's entry byte selects. */
extern s8  D_801F6B60[][2];
extern u8  D_801F6B6C;
extern u8  D_801F6B70;
extern u8  D_801F6B74;

/* The spin-step draw reads six arguments from its two callers; the shared area.h cannot carry it
 * because three other images give Area_LighthouseTraceShift no arguments. */

/* The resident scenario dispatcher that runs the motion helper the scratchpad work byte 0x04 selects. */
s8 func_801FD34C(ScriptState* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);

#endif
