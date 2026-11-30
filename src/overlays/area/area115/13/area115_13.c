/* area115: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area115_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.h"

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

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            pos = &COORD_INT(g_Game.members[0].pos.x);
            if ((Area_CellGetCode(pos[0], COORD_INT(g_Game.members[0].pos.y)) & BYTE_MASK) == 0xA1) {
                for (index = 0; index < 5; index++) {
                    if (g_GameEntryAreaId == D_801F4E90[index][0]) {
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
                    if (g_FishingBestCatch[id & BYTE_MASK] != 0) {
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
            (LOBU(g_SceneEventState.step))++;
            break;

        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventState.mode      = SCENE_EVENT_NONE;
                *state                      = 0;
                g_SceneEventState.selection = 0;
            }
            break;
    }
}

#include "overlays/area/shared/Area_RunCellTypeStep.h"

MATCH void func_801F2EF0(void) {
    AREA_RUN_CELL_TYPE_STEP(D_801F4F48);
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

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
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

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Area_NarrowActorOrClear.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F3420 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F34A4 */
/* Area_RunStepAndSubStep_801F34A4 */
/* func_801F34A4 */
MATCH static void Area_RunStepAndSubStep_801F34A4(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* func_801F34CC */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F3690 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

#include "overlays/area/shared/Area_RaiseHUDBanner.h"

#include "overlays/area/shared/Area_CountHUDBannerHold.h"

#include "overlays/area/shared/Area_StepHUDBannerDown.h"

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
