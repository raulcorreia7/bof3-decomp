#include "area152_13.h"

/* area152: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"
#include "overlays/area/area.h"

/* func_801F2C38 */
MATCH void Area_Init(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 117U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 118U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 139U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 140U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 141U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 142U);
}

/* func_801F2CA8 */
MATCH void Area_WorldMapShowMessage(void){
    WORLD_MAP_SHOW_MESSAGE(g_AreaDragnierWorldMapMessages, WORLD_MAP_MESSAGE_ROWS)}

/* func_801F2DB0 */
MATCH void Area_WorldMapUpdateCellType(void) {
    s32 x;
    s32 y;
    s32 scaled;
    u8* scratch;

    scaled = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;
    x      = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);
    y      = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count);

    scratch                 = SELF(u8);
    *(s32*)(scratch + 0x0C) = x;
    *(s32*)(scratch + 0x10) = y;

    /* The step stores re-read the work cell: the compiler must assume a call
     * may have changed it. */
    if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {
        SELF(Actor)->param.value = 1;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {
        SELF(Actor)->param.value = 2;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {
        SELF(Actor)->param.value = 3;
    } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        SELF(Actor)->param.value = 4;
    } else {
        SELF(Actor)->param.value = 0;
    }

    g_AreaDragnierWorldMapCellTypeStepHandlers[SELF(Actor)->header.mode]();
}

/* area152: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_WorldMapStartScene.inc.c"

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* func_801F2FB0 */
MATCH void Area_WorldMapSelectKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(g_AreaDragnierWorldMapEntryKeys);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F32E0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#define AREA_HUD_RUN_SUBSTEP() Area_RunSubStep()
#include "overlays/area/shared/Area_UpdateHUD.inc.c"

/* func_801F338C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3550 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapSubStepHandlers, SELF(Actor)->vars[0]);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F4038 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F448C */
MATCH static void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierWorldMapCellActorModeHandlers, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F44D0 */
MATCH void Area_WorldMapStartCellActor(void) {
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(152);

#define AREA152_DRAGNIER_WORLD_MAP_ENTRY_KEYS_COUNT 3

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
/* D_801F4C3C */
WorldMapKey g_AreaDragnierWorldMapEntryKeys[AREA152_DRAGNIER_WORLD_MAP_ENTRY_KEYS_COUNT] = {
    {0x0093, 0x09, 0x00},
    {0x0092, 0x02, 0x00},
    {0x0096, 0x0A, 0x00}
};

#define AREA152_EXIT_BYTES      36
#define AREA152_SETUP_BYTES     24
#define AREA152_SCRIPT_COUNT    1
#define AREA152_SCRIPTS14_BYTES 24
#define AREA152_SCRIPTS14_COUNT 3
#define AREA152_STEP_COUNT      1

/* D_801F4C48 */
WorldMapPoint g_AreaMapPoints[AREA152_MAP_POINT_COUNT] ALIGNED(4) = {
    {0x20, 0x2B, 0x1E, 0x00},
};

static u8 s_AreaDragnierWorldMapExits[AREA152_EXIT_BYTES] ALIGNED(4) = {
    0x1F, 0x1D, 0x93, 0x00, 0x00, 0x3B, 0x80, 0x22, 0x00, 0x01, 0x07, 0x00, 0x24, 0x19, 0x92, 0x00, 0x00, 0x1D,
    0x00, 0x2D, 0x00, 0x01, 0x01, 0x00, 0x30, 0x2B, 0x96, 0x00, 0x00, 0x0B, 0x80, 0x1A, 0x00, 0x01, 0x03, 0x00,
};

static u8 s_AreaDragnierWorldMapSetupStream[AREA152_SETUP_BYTES] ALIGNED(4) = {
    0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x58, 0x00, 0x00, 0x00,
    0x00, 0x00, 0xE0, 0x18, 0x00, 0x23, 0x00, 0x1E, 0x03, 0xFF, 0x00, 0x00,
};

/* D_801F4C88 */
void* g_AreaDragnierWorldMapScripts[AREA152_SCRIPT_COUNT] ALIGNED(4) = {(void*)g_AreaDragnierWorldMapScripts};
/* D_801F4C8C */
u8    g_AreaDragnierWorldMapScripts14Stream[AREA152_SCRIPTS14_BYTES] ALIGNED(4) = {
    0x31, 0x07, 0x00, 0x00, 0xEB, 0xDA, 0xE3, 0x05, 0xA1, 0x0E, 0xA0, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0xE8, 0x02, 0xF2, 0x01, 0x22, 0xA2, 0xEF, 0x00};
/* D_801F4CA4 */
u8* g_AreaDragnierWorldMapScripts14[AREA152_SCRIPTS14_COUNT] ALIGNED(4) = {
    g_AreaDragnierWorldMapScripts14Stream, g_AreaDragnierWorldMapScripts14Stream + 0x4,
    g_AreaDragnierWorldMapScripts14Stream + 0x10};
PORT(const) Callback g_AreaSteps[AREA152_STEP_COUNT] = {UI_MessageClearOnCancel};

/* D_801F4CB4 */
AreaLoad g_AreaLoad = {
    s_AreaDragnierWorldMapSetupStream,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaDragnierWorldMapScripts,
    g_AreaDragnierWorldMapScripts14,
    &g_AreaDragnierWorldMapScripts14[1],
    &g_AreaDragnierWorldMapScripts14[2],
    s_AreaDragnierWorldMapExits,
    NULL,
    NULL,
    NULL,
    2,
    0,
    1,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    Area_Init,
};
/* D_801F4CF8 */
WorldMapMessageRow g_AreaDragnierWorldMapMessages[WORLD_MAP_MESSAGE_ROWS] ALIGNED(4) = {
    {{150, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {{146, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}},
    {{147, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}}};

/* D_801F4D58 */
PORT(const)
Callback g_AreaDragnierWorldMapCellTypeStepHandlers[AREA152_CELL_TYPE_STEP_COUNT] ALIGNED(4) = {
    (Callback)Area_WorldMapStartScene, (Callback)Area_WorldMapSelectKeyScript, (Callback)Area_WidenActor,
    (Callback)Area_RequestRestartOnEntryChange, (Callback)Area_ActorZoomOut};

/* D_801F4D6C */
PORT(const)
Callback g_AreaDragnierWorldMapModeHandlers[AREA152_MODE_HANDLER_COUNT] ALIGNED(4) = {(Callback)Area_ActorNextStep,
                                                                                      (Callback)Area_UpdateHUD};

/* D_801F4D74 */
PORT(const)
Callback g_AreaDragnierWorldMapStepHandlers[AREA152_STEP_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Area_SlideScreenLeft, (Callback)Area_SlideScreenX, (Callback)Area_Update,
    (Callback)Area_SlideHUDBannerLeft};

/* D_801F4D84 */
PORT(const)
Callback g_AreaDragnierWorldMapSubStepHandlers[AREA152_SUB_STEP_COUNT] ALIGNED(4) = {
    (Callback)Area_SetScreenBottom, (Callback)Area_RaiseHUDBanner, (Callback)Area_CountHUDBannerHold,
    (Callback)Area_StepHUDBannerDown};

/* D_801F4D94 */
u8 g_AreaDragnierWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES] ALIGNED(4) = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18,
    0x00, 0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50, 0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58,
    0x08, 0x08, 0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08,
    0x48, 0x68, 0x08, 0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58,
    0x08, 0x08, 0x50, 0x60, 0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68, 0x08, 0x08, 0x58, 0x68,
};

/* D_801F4DEC */
WorldMapMarker g_AreaDragnierWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT] ALIGNED(4) = {
    {0x0010, 6,  0x00},
    {0x0080, 8,  0x00},
    {0x0020, 10, 0x00},
    {0x0040, 12, 0x00},
    {0x0008, 14, 0x00},
    {0x0004, 18, 0x00},
};

/* D_801F4E04 */
PORT(const)
Callback g_AreaDragnierWorldMapFlockModeHandlers[AREA152_FLOCK_MODE_COUNT] ALIGNED(4) = {
    (Callback)Area_ActorSpawnFlock, (Callback)Area_ActorStartFlying, (Callback)Area_ActorFly};
/* D_801F4E10 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F4E20 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F4E28 */
PORT(const)
Callback g_AreaDragnierWorldMapCellActorModeHandlers[AREA152_CELL_ACTOR_MODE_COUNT] ALIGNED(4) = {
    (Callback)Area_WorldMapStartCellActor, (Callback)Area_StepStreamSetDrawMode};
