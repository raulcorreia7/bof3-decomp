#include "area033_13.h"

/* area033: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"
#include "overlays/area/area.h"

/* func_801F2C38 */
MATCH void Area_ClearBridgeCellCodes(void) {
    Area_CellSetRect2x2Row(58, 28, 29, 0, 0);
    Area_CellSetRect2x2Row(58, 31, 32, 0, 0);
}

/* func_801F2CD0 */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(17, 21, 0);
    Area_CellSetCode(17, 22, 0);
    Area_CellSetCode(18, 22, 0);
}

/* func_801F2D18 */
MATCH void Area_WorldMapShowMessage(void){
    WORLD_MAP_SHOW_MESSAGE(g_AreaYraalBeforeNueWorldMapMessages, WORLD_MAP_MESSAGE_ROWS)}
#include "overlays/area/shared/Area_StepWorldMapCell.inc.c"

/* func_801F2E20 */
MATCH void Area_StepWorldMapCell(void) {
    AREA_STEP_WORLDMAP_CELL(g_AreaYraalBeforeNueCellStepHandlers);
}

/* area033: code that recurs in other area overlays. */

/* Each access reloads the work cell through g_Self. */
/* func_801F2F94 */
MATCH void Area_SceneInitActor(void) {
    Area_SetupSceneSpriteActor(0xF);
}

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F3020 */
MATCH void Area_SelectWorldMapKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaYraalBeforeNueWorldMapKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3350 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_UpdateSubStepByWork0()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F33FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F35C0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3684 */
MATCH void Area_HUDBoxSlideIn(void) {
    AREA_RAISE_HUD_BANNER_BODY(Area_WorldMapDrawHUD);
}

/* func_801F375C */
MATCH void Area_HUDBoxHold(void) {
    AREA_COUNT_HUD_BANNER_HOLD_BODY(Area_WorldMapDrawHUD);
}

/* func_801F385C */
MATCH void Area_HUDBoxSlideOut(void) {
    AREA_STEP_HUD_BANNER_DOWN_BODY(Area_WorldMapDrawHUD);
}

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

/* func_801F3FF8 */
MATCH void Area_WorldMapDrawHUD(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    Area_DrawHUDSprite(x, y, 4);
    Area_DrawHUDSprite((s16)(x + 0x80), y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (u8*)AREA_MESSAGE_TABLE + g_TextArenaOffset4);
}

/* func_801F40AC */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F4500 */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4544 */
MATCH void Area_StartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints)
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(33);

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
/* D_801F4CB0 */
WorldMapKey g_AreaYraalBeforeNueWorldMapKeys[AREA033_KEY_COUNT] = {
    {0x0017, 0x08, 0x00},
    {0x0008, 0x06, 0x00},
    {0x0007, 0x04, 0x00},
    {0x000E, 0x05, 0x00},
    {0x0013, 0x0A, 0x00},
    {0x0060, 0x02, 0x00}
};

/* D_801F4CC8 */
WorldMapPoint g_AreaMapPoints[AREA033_MAP_POINT_COUNT] ALIGNED(4) = {
    {0x27, 0x2C, 0x1E, 0x00},
    {0x32, 0x24, 0x1E, 0x01},
    {0x2C, 0x31, 0x1E, 0x02},
};
static u8 s_AreaYraalBeforeNueExits[AREA033_EXIT_BYTES] ALIGNED(4) = {
    0x12, 0x15, 0x17, 0x00, 0x00, 0x4A, 0x80, 0x41, 0x00, 0x01, 0x07, 0x00, 0x1B, 0x14, 0x08, 0x00, 0x80, 0x17, 0x00,
    0x02, 0x00, 0x01, 0x05, 0x00, 0x1F, 0x1B, 0x08, 0x00, 0x00, 0x38, 0x00, 0x25, 0x00, 0x01, 0x07, 0x00, 0x16, 0x18,
    0x08, 0x00, 0x00, 0x02, 0x00, 0x0B, 0x00, 0x01, 0x03, 0x00, 0x27, 0x1E, 0x07, 0x00, 0x00, 0x02, 0x00, 0x14, 0x00,
    0x01, 0x03, 0x00, 0x29, 0x1C, 0x07, 0x00, 0x80, 0x15, 0x00, 0x02, 0x00, 0x02, 0x05, 0x00, 0x2B, 0x1E, 0x07, 0x00,
    0x00, 0x26, 0x80, 0x18, 0x01, 0x02, 0x07, 0x00, 0x2F, 0x1E, 0x0E, 0x00, 0x00, 0x02, 0x80, 0x1F, 0x00, 0x01, 0x03,
    0x00, 0x33, 0x1E, 0x0E, 0x00, 0x00, 0x4C, 0x80, 0x22, 0x00, 0x01, 0x07, 0x00, 0x38, 0x1E, 0x13, 0x00, 0x00, 0x02,
    0x80, 0x1B, 0x00, 0x01, 0x03, 0x00, 0x3A, 0x1C, 0x13, 0x00, 0x80, 0x1F, 0x00, 0x03, 0x00, 0x02, 0x05, 0x00, 0x3A,
    0x20, 0x13, 0x00, 0x80, 0x1F, 0x00, 0x4C, 0x00, 0x02, 0x01, 0x00, 0x14, 0x12, 0x60, 0x00, 0x00, 0x02, 0x80, 0x11,
    0x00, 0x01, 0x03, 0x00, 0x16, 0x14, 0x60, 0x00, 0x80, 0x3C, 0x00, 0x50, 0x00, 0x01, 0x01, 0x00,
};
static u8 s_AreaYraalBeforeNueTileRuns[AREA033_TILE_RUN_BYTES] ALIGNED(4) = {
    0x23, 0x1B, 0x87, 0x01, 0x02, 0x80, 0x01, 0x00, 0x39, 0x24, 0x87, 0x01, 0x03, 0x80, 0x01, 0x00,
};
static u8 s_AreaYraalBeforeNueSetupStream[AREA033_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0x80, 0x00, 0x4B, 0x00, 0x00, 0x3A, 0x00, 0x1E, 0x06, 0x00, 0x00, 0x01, 0xF1, 0x02, 0x02, 0x00, 0x00, 0x4B, 0x00,
    0x03, 0x03, 0x00, 0x39, 0x00, 0x22, 0x04, 0x02, 0x00, 0x89, 0xFF, 0xFF, 0x00, 0xFE, 0xF1, 0x02, 0x1C, 0x10, 0x00,
    0x4B, 0x00, 0x03, 0x03, 0x00, 0x2E, 0x00, 0x1E, 0x06, 0x00, 0x00, 0x09, 0x00, 0x11, 0x10, 0x00, 0x4B, 0x00, 0x03,
    0x03, 0x00, 0x16, 0x00, 0x13, 0x06, 0x00, 0x00, 0x09, 0x00, 0x12, 0xFE, 0xF1, 0x02, 0x05, 0x00, 0x00, 0x4B, 0x00,
    0x03, 0x03, 0x00, 0x10, 0x00, 0x15, 0x04, 0x02, 0x00, 0x09, 0x00, 0x0B, 0x01, 0x10, 0x00, 0x4B, 0x00, 0x03, 0x03,
    0x00, 0x10, 0x00, 0x16, 0x06, 0x00, 0x00, 0x09, 0x00, 0x0B, 0xFE, 0xF1, 0x02, 0x18, 0x10, 0x00, 0x4B, 0x00, 0x03,
    0x03, 0x00, 0x14, 0x00, 0x12, 0x06, 0x00, 0x00, 0x09, 0xFF, 0xFF, 0xFE, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xE0, 0x18, 0x00, 0x0A, 0x00, 0x00, 0x02, 0xE0, 0x18, 0x00, 0x14, 0x00, 0x14, 0x03, 0xE0, 0x18, 0x00, 0x1C, 0x00,
    0x28, 0x03, 0xE0, 0x18, 0x00, 0x23, 0x00, 0x1E, 0x02, 0xE0, 0x18, 0x00, 0x37, 0x00, 0x46, 0x03, 0xE0, 0x18, 0x00,
    0x46, 0x00, 0x32, 0x02, 0xE0, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00,
};
static u8 s_AreaYraalBeforeNueScriptStream[AREA033_SCRIPT_STREAM_BYTES] ALIGNED(4) = {
    0xDE, 0x00, 0xFF, 0x00, 0xDE, 0x01, 0xFF, 0x00,
};
/* D_801F4E4C */
u8* g_AreaScripts[AREA033_SCRIPT_COUNT] = {s_AreaYraalBeforeNueScriptStream, s_AreaYraalBeforeNueScriptStream + 0x4};
/* D_801F4E54 */
PORT(const)
Callback g_AreaAreaScripts[AREA033_AREA_SCRIPT_COUNT] = {Area_ClearBridgeCellCodes, Area_ClearCellCodes,
                                                         UI_MessageClearOnCancel};

/* D_801F4E60 */
AreaLoad g_AreaLoad = {
    s_AreaYraalBeforeNueSetupStream,
    NULL,
    &g_AreaAreaScripts[2],
    NULL,
    g_AreaScripts,
    NULL,
    NULL,
    NULL,
    s_AreaYraalBeforeNueExits,
    NULL,
    NULL,
    s_AreaYraalBeforeNueTileRuns,
    13,
    1,
    1,
    0,
    &g_AreaAreaScripts[2],
    NULL,
    g_AreaAreaScripts,
    NULL,
};

/* D_801F4EA4 */
WorldMapMessageRow g_AreaYraalBeforeNueWorldMapMessages[WORLD_MAP_MESSAGE_ROWS] = {
    {{8, 5, 5, 5, 5, 5, 5, 5, 13, 5, 5, 5, 5, 5, 5, 5}},
    {{96, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6}},
    {{23, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7}},
    {{7, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8}},
    {{14, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9}},
    {{19, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10}}};

/* D_801F4F64 */
PORT(const)
Callback g_AreaYraalBeforeNueCellStepHandlers[WORLD_MAP_CELL_STEP_COUNT] = {
    Area_SceneInitActor, Area_SelectWorldMapKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_ActorZoomOut};
/* D_801F4F78 */
PORT(const) Callback g_AreaModeHandlers[WORLD_MAP_MODE_COUNT] = {Area_ActorNextStep, Area_UpdateHUD};
/* D_801F4F80 */
PORT(const)
Callback g_AreaStepHandlers[AREA033_STEP_HANDLER_COUNT] = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update,
                                                           Area_SlideHUDBannerLeft};
/* D_801F4F90 */
PORT(const)
Callback g_AreaSubStepHandlers[WORLD_MAP_HUD_STEP_COUNT] = {Area_SetScreenBottom, Area_HUDBoxSlideIn, Area_HUDBoxHold,
                                                            Area_HUDBoxSlideOut};

/* D_801F4FA0 */
u8 g_AreaYraalBeforeNueHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES] ALIGNED(4) = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18,
    0x00, 0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50, 0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58,
    0x08, 0x08, 0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08,
    0x48, 0x68, 0x08, 0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58,
    0x08, 0x08, 0x50, 0x60, 0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68, 0x08, 0x08, 0x58, 0x68,
};
/* D_801F4FF8 */
WorldMapMarker g_AreaYraalBeforeNueHUDMarkers[AREA_HUD_MARKER_COUNT] ALIGNED(4) = {
    {0x0010, 6,  0x00},
    {0x0080, 8,  0x00},
    {0x0020, 10, 0x00},
    {0x0040, 12, 0x00},
    {0x0008, 14, 0x00},
    {0x0004, 18, 0x00},
};

/* D_801F5010 */
PORT(const)
Callback g_AreaFlockModeHandlers[AREA033_FLOCK_MODE_COUNT] = {Area_ActorSpawnFlock, Area_ActorStartFlying,
                                                              Area_ActorFly};

/* D_801F501C */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F502C */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F5034 */
PORT(const)
Callback g_AreaMode2ModeHandlers[AREA033_MODE2_HANDLER_COUNT] ALIGNED(4) = {Area_StartCellActor,
                                                                            Area_StepStreamSetDrawMode};
