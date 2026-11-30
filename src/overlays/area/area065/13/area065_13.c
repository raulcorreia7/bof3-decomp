#include "area065_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.h"

#include "overlays/area/shared/Fishing_ShowLocation.h"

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

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            pos = &COORD_INT(g_Game.members[0].pos.x);
            if ((Area_CellGetCode(pos[0], COORD_INT(g_Game.members[0].pos.y)) & BYTE_MASK) == 0xA1) {
                for (index = 0; index < 11; index++) {
                    if (g_GameEntryAreaId == D_801F50FC[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)D_801F50FC[index][g_ScenarioState.scenario_id]);
            } else {
                at    = pos;
                point = (WorldMapPoint*)D_801F4DE0;
                for (;;) {
                    s16 x = at[0];

                    if (x == point->x && at[2] == point->y) {
                        break;
                    }
                    point++;
                }
                for (index = 0; index < 2; index++) {
                    if (point->type == D_801F525C[index].type) {
                        break;
                    }
                }
                count = 1;
                slot  = 0;
                dest  = (u8*)g_TextVariables;
                from  = D_801F525C[index].fish_id;
            next:
                id = *from;
                if ((id & BYTE_MASK) != GAME_NONE) {
                    if (g_FishingBestCatch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = D_801F5268;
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

MATCH void func_801F2F24(void) {
    AREA_RUN_CELL_TYPE_STEP(D_801F5274);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

MATCH static void func_801F3098(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x53);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH static void func_801F3124(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4DB4);
}

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F3454 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

static void Area_RunStep(void);    /* extern */
static void Area_RunSubStep(void); /* extern */

/* func_801F34D8 */
MATCH static void Area_RunStepAndSubStep(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* func_801F3500 */
MATCH void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(D_801F5290, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F36C4 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F52A0, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

/* func_801F3788 */
MATCH static void Area_HudBoxSlideIn(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->screen_y -= 0xA;
    if (actor->screen_y < 0xC9) {
        actor->work[0]++;
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.unk_0B != 0) {
        goto force; /* skips the 0x100 test: force state byte 0x03 */
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto force; /* skips the 0x100 test: force state byte 0x03 */
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done; /* skips the forced write: panel `0x5C` draws next */
    }
force:
    SELF(Actor)->work[0] = 3;
done:
    func_801F40FC(92, SELF(Actor)->screen_y);
}

/* func_801F3860 */
MATCH static void Area_HudBoxHold(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->param.unk_0B == 0) {
        work->timer++;
        work = SELF(Actor);
        if (work->timer >= 90) {
            work->param.unk_0B++;
        }
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.unk_0B != 0) {
        goto bump; /* skips the 0x100 test: advance state byte 0x03 */
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto bump; /* skips the 0x100 test: advance state byte 0x03 */
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done; /* skips the advance: panel `0x5C` draws next */
    }
bump:
    SELF(Actor)->work[0]++;
done:
    func_801F40FC(92, SELF(Actor)->screen_y);
}

/* func_801F3960 */
MATCH static void Area_HudBoxSlideOut(void) {
    Actor* actor;
    s32    armed;

    actor = SELF(Actor);
    actor->screen_y += 0xA;
    if (actor->screen_y >= 0xF0) {
        actor->work[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        armed                = 1;
        SELF(Actor)->work[0] = armed;
    }
    func_801F40FC(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
