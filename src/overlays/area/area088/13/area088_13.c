/* area088: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area088_13.h"

/* func_801F2C04 */
MATCH static s32 Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_TrailStart(void) {
    s32 i;

    i                        = 0;
    SELF(Actor)->pos.x.fixed = TO_COORD(1);
    SELF(Actor)->pos.y.fixed = TO_COORD(37);
    SELF(Actor)->pos.z.fixed = 0x03800000;
    FAKE_BARRIER(); /* FAKE: keeps the D_800E4B3E store below the work stores */
    D_800E4B3E = 0x60;
    do {
        Trail_Update(AREA_TRAIL);
        i += 1;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2CE4 */
MATCH s32 Area_TrailRise(void) {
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

#include "shared/Trail_Update.h"

#include "shared/Trail_Draw.h"

#include "shared/MATH_AverageAngle.h"

/* func_801F3600 */
#include "shared/GFX_DrawFan.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.h"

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

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            pos = &COORD_INT(g_Game.members[0].pos.x);
            if ((Area_CellGetCode(pos[0], COORD_INT(g_Game.members[0].pos.y)) & BYTE_MASK) == 0xA1) {
                for (index = 0; index < 7; index++) {
                    if (g_GameEntryAreaId == D_801F6090[index][0]) {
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
                    if (g_FishingBestCatch[id & BYTE_MASK] != 0) {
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
                g_SceneEventState.mode      = SCENE_EVENT_NONE;
                *state                      = 0;
                g_SceneEventState.selection = 0;
            }
            break;
    }
}

#include "overlays/area/shared/Area_RunCellTypeStep.h"

MATCH void func_801F3A50(void) {
    AREA_RUN_CELL_TYPE_STEP(D_801F61A0);
}

MATCH static void func_801F3BC4(void) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(0x157);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_RunSubStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH static void func_801F3C50(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F5900);
}

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3F80 */
MATCH static void Area_RunMode_801F3F80(void) {
    SYS_DISPATCH_BYTE(D_801F61B4, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F4004 */
/* Area_RunStepAndSubStep_801F4004 */
/* func_801F4004 */
MATCH static void Area_RunStepAndSubStep_801F4004(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F402C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41F0 */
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

Callback g_AreaModeHandlers[9] = {
    Area_TrailStart, (Callback)Area_TrailRise, Area_TrailHold, Area_TrailFade, Area_AdvanceMode, Area_AdvanceMode_801F2EA8, Area_AdvanceMode_801F2EC8, Area_AdvanceMode_801F2EE8, Area_ClearActor,
};

/* The world-map entry keys: g_GameEntryAreaId and the script mode it selects. */
WorldMapKey D_801F5900[7] = {{0x0067, 0x04, 0x00}, {0x004A, 0x05, 0x00}, {0x0052, 0x0A, 0x00}, {0x003A, 0x08, 0x00}, {0x0080, 0x07, 0x00}, {0x004B, 0x09, 0x00}, {0x0072, 0x02, 0x00}};
