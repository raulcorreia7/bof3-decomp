/* area087: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area087_13.h"
#include "menu/save_data.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

#include "overlays/area/shared/Fishing_ShowLocation.inc.c"

MATCH void func_801F2C6C(void) {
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
                for (index = 0; index < 10; index++) {
                    if (g_GameArea.request_area_id == D_801F55D8[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)D_801F55D8[index][g_ScenarioState.scenario_id]);
            } else {
                at    = pos;
                point = (WorldMapPoint*)D_801F4DD4;
                for (;;) {
                    s16 x = at[0];

                    if (x == point->x && at[2] == point->y) {
                        break;
                    }
                    point++;
                }
                for (offset = 0, index = 0; index < 3; index++, offset += 5) {
                    if (point->type == D_801F5718[offset]) {
                        break;
                    }
                }
                count = 1;
                slot  = 0;
                dest  = (u8*)g_TextVariables;
                from  = D_801F5719 + index * 5;
            next:
                id = *from;
                if ((id & BYTE_MASK) != GAME_NONE) {
                    if (g_SaveData.fish_best_catch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = D_801F5728;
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
                    if (count < 5) {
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

MATCH void func_801F2F20(void) {
    AREA_RUN_CELL_TYPE_STEP(D_801F5734);
}

MATCH void func_801F3094(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x156);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH void func_801F3120(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4DAC);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3450 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F34D4 */
/* Area_RunStepAndSubStep_801F34D4 */
/* func_801F34D4 */
MATCH void Area_RunStepAndSubStep_801F34D4(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F34FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F36C0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

/* func_801F3784 */
MATCH void Area_RaiseHUDBanner(void) {
    SELF(Actor)->screen_y -= 0xA;
    if (SELF(Actor)->screen_y < 0xC9) {
        SELF(Actor)->vars[0]++;
    }

    if ((D_801454F2 != 0 && SELF(Actor)->param.value != 0) || g_GameStateIndex == GAME_REQUEST_MESSAGE || GAME_SCRIPT_ACTIVE() != 0) {
        SELF(Actor)->vars[0] = 3;
    }
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
