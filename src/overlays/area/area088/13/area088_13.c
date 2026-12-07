/* area088: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area088_13.h"
#include "menu/save_data.h"

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C48 */
MATCH static void Area_TrailStart(void) {
    s32 i;

    i                        = 0;
    SELF(Actor)->pos.x.fixed = TO_COORD(1);
    SELF(Actor)->pos.y.fixed = TO_COORD(37);
    SELF(Actor)->pos.z.fixed = 0x03800000;
    FAKE_ORDER_FENCE(); /* FAKE: keeps the D_800E4B3E store below the work stores */
    D_800E4B3E = 0x60;
    do {
        Trail_Update(AREA_TRAIL);
        i += 1;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2CE4 */
MATCH static void Area_TrailRise(void) {
    u8  tick;
    s32 x;

    tick               = SELF(Actor)->timer;
    SELF(Actor)->timer = tick + 1;
    if (tick == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
    }
    Trail_Update(AREA_TRAIL);
    Trail_Draw(AREA_TRAIL);
    x                        = SELF(Actor)->pos.x.fixed + TO_COORD(1);
    SELF(Actor)->pos.x.fixed = x;
    if (x == TO_COORD(23)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D80 */
MATCH static void Area_TrailHold(void) {
    u8 remaining;

    Trail_Update(AREA_TRAIL);
    Trail_Draw(AREA_TRAIL);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E04 */
MATCH static void Area_TrailFade(void) {
    Trail_Update(AREA_TRAIL);
    Trail_Draw(AREA_TRAIL);
    D_800E4B3E -= 6;
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2E88 */
MATCH static void Area_AdvanceMode(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2EA8 */
MATCH static void Area_AdvanceMode_801F2EA8(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2EC8 */
MATCH static void Area_AdvanceMode_801F2EC8(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2EE8 */
MATCH static void Area_AdvanceMode_801F2EE8(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2F08 */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F3600 */
/* Shared code, placed here for link order. */
#include "shared/Trail_Run.inc.c"

/* func_801F3600 */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F3798 */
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
                for (index = 0; index < 7; index++) {
                    if (g_GameArea.request_area_id == D_801F6090[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)D_801F6090[index][g_ScenarioState.scenario_id]);
            } else {
                at    = pos;
                point = (WorldMapPoint*)D_801F591C;
                for (;;) {
                    s16 x = at[0];

                    if (x == point->x && at[2] == point->y) {
                        break;
                    }
                    point++;
                }
                for (offset = 0, index = 0; index < 3; index++, offset += 12) {
                    if (point->type == D_801F6170[offset]) {
                        break;
                    }
                }
                count = 1;
                slot  = 0;
                dest  = (u8*)g_TextVariables;
                from  = D_801F6171 + index * 12;
            next:
                id = *from;
                if ((id & BYTE_MASK) != GAME_NONE) {
                    if (g_SaveData.fish_best_catch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = D_801F6194;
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
                    if (count < 12) {
                        goto next;
                    }
                }
                UI_MessageStartArea((s16)(index + 22));
            }
            g_GameStateIndex = GAME_REQUEST_MESSAGE;
            g_SceneEventStep_u8[0]++;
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

MATCH void func_801F3A50(void) {
    AREA_RUN_CELL_TYPE_STEP(D_801F61A0);
}

MATCH void func_801F3BC4(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x157);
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

MATCH void func_801F3C50(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F5900);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3F80 */
MATCH static void Area_UpdateMode_801F3F80(void) {
    SYS_DISPATCH_BYTE(D_801F61B4, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F4004 */
/* Area_RunStepAndSubStep_801F4004 */
/* func_801F4004 */
MATCH void Area_RunStepAndSubStep_801F4004(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F402C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41F0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* D_801F58DC */
Callback g_AreaModeHandlers[9] = {
    Area_TrailStart, (Callback)Area_TrailRise, Area_TrailHold, Area_TrailFade, Area_AdvanceMode, Area_AdvanceMode_801F2EA8, Area_AdvanceMode_801F2EC8, Area_AdvanceMode_801F2EE8, Area_ClearActor,
};

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
WorldMapKey D_801F5900[7] = {{0x0067, 0x04, 0x00}, {0x004A, 0x05, 0x00}, {0x0052, 0x0A, 0x00}, {0x003A, 0x08, 0x00}, {0x0080, 0x07, 0x00}, {0x004B, 0x09, 0x00}, {0x0072, 0x02, 0x00}};
