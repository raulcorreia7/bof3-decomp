#ifndef OVERLAY_AREA_MAP_H
#define OVERLAY_AREA_MAP_H

#include "types.h"
#include "psx/psyq.h"
#include "slus/part.h"
#include "menu/gameui.h"

/* One status sprite cell: the size index selects a width and height row from g_SpriteSizes. */
typedef struct SpriteCell {
    u8 size; /* 0x00 low nibble indexes D_8017F53C */
    u8 x;    /* 0x01 signed offset; retail reads it as (s8) */
    u8 y;    /* 0x02 signed offset; retail reads it as (s8) */
    u8 u;    /* 0x03 */
    u8 v;    /* 0x04 */
} SpriteCell;

ASSERT_SIZE(SpriteCell, 0x5);

/* The 0xC-byte panel sort rows at 0x80147CFC: func_8015AD00 fills one row per quad, Area_DrawGridActors walks the list, and MATH_SwapVectors swaps two rows. */
typedef struct PanelSortItem {
    u8* primitive; /* 0x00 */
    u16 z;         /* 0x04 - largest projected z of the quad; `lh` reads */
    u16 tagged_z;  /* 0x06 - copy of z; bit 15 is the live-row tag */
    u8* work;      /* 0x08 */
} PanelSortItem;

ASSERT_SIZE(PanelSortItem, 0xC);
/* The executable's area map, camera, cell and scene functions, in address order. */
extern void Area_SceneDraw(void);
void        Area_SwapGridActors(s32 first, s32 second);
extern void Area_SwapActors(s32 first, s32 second);
extern void Area_DrawActors(void);
extern void Area_DrawObjectSprite(void);
extern void Area_BuildClut(u16* dest);
void        Area_SetDrawMode(void);
void        Area_AddGridActor(void);
extern void Area_AddActor(void);
bool        Area_SceneSelectRecord(s32 wanted_id);

void        Area_RunSetupStream(u8* cursor);
void        Area_CellSetCode(s32 column, s32 row, u8 code);
/* Area_MoveActorRoute */
void        Area_MoveActorRoute(ScriptState* sub, s32 route);
void        Area_StepIdleActorTimer(void);
void        Area_UpdateIdleActor(void);
void        Area_RunWalk(void);
/* Area_SetFacingOffsetX */
void        Area_SetFacingOffsetX(u8 route_index);
/* Area_ScrollStartRoute */
void        Area_ScrollStartRoute(s8 route_index);
void        Area_CellLoadRowsPrev(void);
void        Area_CellLoadRowsNext(void);
void        Area_InitMapRenderer(void);
void        Area_BundleApplyObjects(void);
extern void Area_CellRefreshGrid(void);
void        Area_ScrollAdvance(s16 height);
s32         Area_CellSetPalette(s32 x, s32 y);
u8          Area_CellClearPalette(s32 x, s32 y);
void        Area_CellClear(s32 x, s32 y);
extern s32  Area_ApplyTileToQuad(u32 part_word, POLY_FT4* prim, s32 mode);
s32         Area_CellGetId(s32 x, s32 y);
POLY_FT4*   Area_CellFindQuad(s32 column, s32 row);
void        Area_CellAddPrim(s32 x, s32 y, s32 depth, s32 size);
void        Area_PaletteUpdateTint(s32 delta);
void        Area_CellDrawLayer(s32 layer);
void        Area_SceneAddPrim(s32 scene);
s8          Area_TestCondition(s32 request);
void        Area_CellDrawQuad(s32 mask, s32 index);
void        Area_DrawParts(ScenePart* part_list, s32 x, s32 y);
void        Area_SceneDrawSprite(u8* record, s32 origin_x, s32 origin_y);
void        Area_BundleRunOpcodes(void);
void        Area_PaletteCycle(void);
void        Area_ReadTintRecord(u8* record);
void        Area_PaletteApplyTint(s32 column_mask, s32 row_mask, s32 red, s32 green, s32 blue);
void        Area_CellWriteRecord(u8* cell);
extern void Area_BundleRunRecords(void);
void        Area_AnimateClut(u8* palette_list);
void        Area_DrawGouraudQuad(u32* record);
void        Area_CellIndex(void);
void        Area_UpdateParty(void);
s32         Area_CellGetCode(s32 x, s32 y);
void        Area_SceneDispatch(void);
void        Area_SceneInit(void);
/* func_800C3254 (boss055), func_8014CE48 (slus), func_801F3DCC (area198) */
extern s32  Area_RoundSpriteCoordinate(s32 pair, s32 step);
void        Area_SceneStepTimer(void);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_AREA_MAP_H_LOCAL)
#define OVERLAY_AREA_MAP_H_LOCAL

void        Area_WaitWindowEffect(u32 wait_steps);
void        Area_RunFrame(void);
void        Area_RunLoadingFrame(void);
void        Area_SetXFixed(Actor* entity);
void        Area_RunSetupRecords(u8* script);
void        Area_RunSetupIf(u8* cursor);
void        Area_RunSetupIfNot(u8* cursor);
u8*         Area_RunSetupBranch(u8* script);
u8*         Area_SkipSetupBranch(u8* script);
u8*         Area_RunSetupIfChain(u8* script);
u8*         Area_SkipSetupIf(u8* script);
u8*         Area_SkipSetupIfChain(u8* script);
u8*         Area_RunSetupRecord(u8* script);
void        Area_ScrollInitRoute(void* packed_selector);
void        Area_SetEntityCallback(void* selector);
void        Area_GrabLadder(void);
s32         Area_IsStepTooHigh(s16 from_x0, s16 from_x1, s16 from_y0, s16 from_y1, u8 probe_mode);
s32         Area_GetActorFacingStepX(void);
u8          Area_CellTestCorners(s32 pos_x, s32 pos_y, s32 flag, s32 wanted_code, u8 mask_cells);
extern void Area_DrawGridActors(void);
u32         Area_GetWidth(s32 map_column, s32 map_row);
extern void Area_DrawSpriteCell(s32 mirror, SpriteCell* cell, u16 clut);
void        Area_CellLoadColumnPrev(void);
void        Area_CellLoadColumnNext(void);
extern s32  Area_CellDrawRing(void);
extern void Area_CellResetPacketLists(void);
extern void Area_CellSortPackets(void);
extern void Area_CellGet(s32 px, s32 py, AreaCell* out);
extern s32  Area_CellUpload(s32 column, s32 row, POLY_FT4* context, s32 slot);
extern u16  Area_CellAllocPrimSlot(void);
extern void Area_CellReleasePrims(AreaCell* entry);
extern void Area_CellFreePrimSlot(u16 prim_slot);
void        Area_DrawPartQuads(ScenePart* parts, s32 shift_x, s32 shift_y);
void        Area_DrawPartAnimation(ScenePart* parts, s32 origin_x, s32 origin_y);
void        Area_CellDrawAtPoint(u8* unit, s32 x, s32 y);
void        Area_DrawGouraudQuads(ScenePart* parts, s32 shift_x, s32 shift_y);
void        Area_CellDrawSides(u8* record, s32 cell_x, s32 cell_y);
void        Area_WalkTurnFromHighStep(s16 probe_x, s16 probe_y);
void        Area_CheckWalkCells(s16 from_x, s16 from_y);

/* Control records of the area setup stream. */
typedef enum AreaSetupControl {
    AREA_SETUP_CONTROL_IF                   = 0xF0, /* run the block when the area test holds */
    AREA_SETUP_CONTROL_IF_NOT               = 0xF1, /* run the block when the area test fails */
    AREA_SETUP_CONTROL_IF_CHAIN             = 0xF4, /* run the branch of the first test that holds */
    AREA_SETUP_CONTROL_CHAIN_END            = 0xF5, /* ends an if chain */
    AREA_SETUP_CONTROL_CHAIN_ELSE_IF        = 0xF6, /* next test of an if chain */
    AREA_SETUP_CONTROL_CHAIN_ELSE           = 0xF7, /* default branch of an if chain */
    AREA_SETUP_CONTROL_CHAIN_BRANCH_END     = 0xF8, /* ends one branch of an if chain */
    AREA_SETUP_CONTROL_SET_SCENARIO_ID_BYTE = 0xF9, /* args: [id]; set D_8014820C to the byte */
    AREA_SETUP_CONTROL_SET_SCENARIO_ID      = 0xFA, /* set D_8014820C to the scenario id */
    AREA_SETUP_CONTROL_BLOCK_ELSE           = 0xFD, /* switches an if block between running and skipping its records */
    AREA_SETUP_CONTROL_BLOCK_END            = 0xFE, /* ends an if block */
    AREA_SETUP_CONTROL_STREAM_END           = 0xFF, /* ends the stream */
} AreaSetupControl;

u8* Area_RunSetupBlockStep(u8* cursor, s8* in_else, u8* ends_left);
u8* Area_SkipSetupBlockStep(u8* cursor, s8* in_else, u8* ends_left);
u8* Area_RunSetupChainBody(u8* cursor);
u8* Area_SkipSetupChainBody(u8* cursor);

void Area_ScrollUpdateWalk(void);
void Area_SetWalkVelocity(void);

#endif
