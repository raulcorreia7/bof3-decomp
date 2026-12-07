/* area115: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area115_13.h"
#include "menu/save_data.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

static void Area_UpdateSubStepByWork0(void);

/* func_801F2C38 */
MATCH void Fishing_ShowLocation(void) {
    s8*            state;
    s16*           pos;
    s16*           at;
    WorldMapPoint* point;
    u8*            dest;
    u8*            src;
    u8*            from;
    s32            slot;
    s32            offset;
    s32            index;
    s32            count;
    s32            i;
    s32            value;
    u8             blank;
    u32            id;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            pos = &COORD_INT(g_Game.members[0].pos.x);
            if ((Area_CellGetCode(pos[0], COORD_INT(g_Game.members[0].pos.y)) & BYTE_MASK) == 0xA1) {
                for (index = 0; index < 5; index++) {
                    if (g_GameArea.request_area_id == D_801F4E90[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)D_801F4E90[index][g_ScenarioState.scenario_id]);
            } else {
                at    = pos;
                point = (WorldMapPoint*)D_801F4D90;
                for (;;) {
                    s16 x = at[0];

                    if (x == point->x && at[2] == point->y) {
                        break;
                    }
                    point++;
                }
                for (index = 0; index < 2; index++) {
                    if (point->type == D_801F4F30[index].type) {
                        break;
                    }
                }
                count = 1;
                slot  = 0;
                dest  = (u8*)g_TextVariables;
                from  = D_801F4F30[index].fish_id;
            next:
                id = *from;
                if ((id & BYTE_MASK) != GAME_NONE) {
                    if (g_SaveData.fish_best_catch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = D_801F4F3C;
                        } else {
                            src = Item_GetRecord(ITEM_CATEGORY_ITEM, (id + 0x38) & BYTE_MASK);
                        }
                        for (i = 0; i < 12; i++) {
                            dest[i] = src[i];
                        }
                    } else {
                        blank = 0x5C;
                        for (i = 11; i >= 0; i--) {
                            dest[i] = blank;
                        }
                    }
                    D_801490E4[slot] = 0;
                    slot += 32;
                    dest += 0x20;
                    count++;
                    from++;
                    if (count < 6) {
                        goto next;
                    }
                }
                UI_MessageStartArea((s16)(index + 22));
            }
            g_GameStateIndex = GAME_REQUEST_MESSAGE;
            (LOBU(g_SaveData.scene_event.step))++;
            break;

        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                *state                           = 0;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunCellTypeStep.inc.c"

MATCH void func_801F2EF0(void) {
    AREA_RUN_CELL_TYPE_STEP(g_AreaCellTypeStepHandlers);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

MATCH void func_801F3064(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x1C7);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH static void func_801F30F0(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4D7C);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_NarrowActorOrClear.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3420 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F34A4 */
/* Area_RunStepAndSubStep_801F34A4 */
/* func_801F34A4 */
MATCH static void Area_RunStepAndSubStep_801F34A4(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* func_801F34CC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3690 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
WorldMapKey D_801F4D7C[5] = {{0x0001, 0x04, 0x00}, {0x0015, 0x05, 0x00}, {0x002B, 0x06, 0x00}, {0x0074, 0x02, 0x00}, {0x0023, 0x07, 0x00}};

/* The map points: x, y, area and type; the rows after the first hold other records at the same stride. */
WorldMapPoint D_801F4D90[64] = {
    {0x2D, 0x25, 0x81, 0x09}, {0x1F, 0x3D, 0x81, 0x0A}, {0x1A, 0x20, 0x01, 0x00}, {0x00, 0x33, 0x80, 0x27}, {0x01, 0x03, 0x07, 0x00}, {0x30, 0x3B, 0x15, 0x00}, {0x80, 0x29, 0x00, 0x0A},
    {0x01, 0x02, 0x05, 0x00}, {0x1A, 0x35, 0x2B, 0x00}, {0x80, 0x23, 0x00, 0x02}, {0x00, 0x01, 0x05, 0x00}, {0x27, 0x1B, 0x74, 0x00}, {0x00, 0x10, 0x00, 0x2E}, {0x00, 0x01, 0x01, 0x00},
    {0x37, 0x29, 0x23, 0x00}, {0x80, 0x03, 0x00, 0x0E}, {0x00, 0x01, 0x03, 0x00}, {0x3C, 0x2B, 0x23, 0x00}, {0x00, 0x4F, 0x00, 0x38}, {0x00, 0x01, 0x07, 0x00}, {0x41, 0x2B, 0x10, 0x00},
    {0x00, 0x19, 0x00, 0x3B}, {0x00, 0x01, 0x03, 0x00}, {0xE0, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0xE0}, {0x0E, 0x00, 0x2F, 0x00}, {0x25, 0x00, 0xE0, 0x0E}, {0x00, 0x1F, 0x00, 0x3F},
    {0x01, 0xE0, 0x58, 0x00}, {0x00, 0x00, 0x00, 0x00}, {0xE0, 0x18, 0x00, 0x14}, {0x00, 0x14, 0x02, 0xE0}, {0x18, 0x00, 0x1C, 0x00}, {0x28, 0x03, 0xE0, 0x18}, {0x00, 0x22, 0x00, 0x1E},
    {0x02, 0xE0, 0x18, 0x00}, {0x2D, 0x00, 0x46, 0x02}, {0xE0, 0x18, 0x00, 0x37}, {0x00, 0x32, 0x02, 0xF0}, {0x00, 0x08, 0xF1, 0x02}, {0x08, 0x15, 0x00, 0x52}, {0x00, 0x03, 0x03, 0x00},
    {0x3A, 0x00, 0x2A, 0x06}, {0x00, 0x00, 0x01, 0xFF}, {0xFF, 0xFE, 0xFE, 0xFF}, {0x44, 0x4E, 0x1F, 0x80}, {0x04, 0x2C, 0x1F, 0x80}, {0xEC, 0x4D, 0x1F, 0x80}, {0x00, 0x00, 0x00, 0x00},
    {0x48, 0x4E, 0x1F, 0x80}, {0x00, 0x00, 0x00, 0x00}, {0x44, 0x4E, 0x1F, 0x80}, {0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00}, {0x98, 0x4D, 0x1F, 0x80},
    {0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00}, {0x06, 0x00, 0x01, 0x00}, {0x48, 0x4E, 0x1F, 0x80}, {0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00},
};

u16 D_801F4E90[5][16] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},  {116, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, {43, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3},
    {21, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4}, {35, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5},
};

FishingLocationRow D_801F4F30[2] = {
    {0x09, {0x05, 0x06, 0x07, 0xFF, 0xFF}},
    {0x0A, {0x01, 0x03, 0x04, 0x09, 0x16}},
};

u8 D_801F4F3C[12] = {
    0x4D, 0x61, 0x6E, 0x69, 0x6C, 0x6C, 0x6F, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* D_801F4F48 */
Callback g_AreaCellTypeStepHandlers[5] = {func_801F3064, func_801F30F0, Area_WidenActor, Area_RequestRestartOnEntryChange, Area_NarrowActorOrClear};

/* D_801F4F5C */
Callback g_AreaModeHandlers[2] = {Area_ActorNextStep, Area_RunStepAndSubStep_801F34A4};

/* Shared code, placed here for link order. */
#include "overlays/area/shared/g_AreaStepHandlers.inc.c"

/* D_801F4F74 */
Callback g_AreaSubStepHandlers[4] = {Area_SetScreenBottom, Area_RaiseHUDBanner, Area_CountHUDBannerHold, Area_StepHUDBannerDown};

u8 D_801F4F84[112] = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18, 0x00, 0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50,
    0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58, 0x08, 0x08, 0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08, 0x48, 0x68,
    0x08, 0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58, 0x08, 0x08, 0x50, 0x60, 0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68,
    0x08, 0x08, 0x58, 0x68, 0x10, 0x00, 0x06, 0x00, 0x80, 0x00, 0x08, 0x00, 0x20, 0x00, 0x0A, 0x00, 0x40, 0x00, 0x0C, 0x00, 0x08, 0x00, 0x0E, 0x00, 0x04, 0x00, 0x12, 0x00,
};
