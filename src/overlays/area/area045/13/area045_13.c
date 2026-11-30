#include "area045_13.h"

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
                for (index = 0; index < 11; index++) {
                    if (g_GameEntryAreaId == D_801F51BC[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)D_801F51BC[index][g_ScenarioState.scenario_id]);
            } else {
                at    = pos;
                point = (WorldMapPoint*)D_801F4DA4;
                for (;;) {
                    s16 x = at[0];

                    if (x == point->x && at[2] == point->y) {
                        break;
                    }
                    point++;
                }
                for (offset = 0, index = 0; index < 3; index++, offset += 5) {
                    if (point->type == D_801F531C[offset]) {
                        break;
                    }
                }
                count = 1;
                slot  = 0;
                dest  = (u8*)g_TextVariables;
                from  = D_801F531D + index * 5;
            next:
                id = *from;
                if ((id & BYTE_MASK) != GAME_NONE) {
                    if (g_FishingBestCatch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = D_801F532C;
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

/* Area_StepByCellCode */
/* Area_StepByCellCode */
/* func_801F2EEC */
MATCH static void Area_StepByCellCode(void) {
    AREA_STEP_BY_CELL_CODE(g_AreaCellCodeStepHandlers);
}

#include "overlays/area/shared/func_801F3060.h"

#include "overlays/area/shared/func_801F30EC.h"

static void Actor_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F341C */
MATCH static void Area_RunMode_801F341C(void) {
    SYS_DISPATCH_BYTE(D_801F534C, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

void func_801F34C8(void); /* extern */
void func_801F368C(void); /* extern */

#include "overlays/area/shared/func_801F34A0.h"

MATCH void func_801F34C8(void) {
    SYS_DISPATCH_BYTE(D_801F5354, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

MATCH void func_801F368C(void) {
    SYS_DISPATCH_BYTE(D_801F5364, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

#include "overlays/area/shared/func_801F3750.h"

#include "overlays/area/shared/func_801F3828.h"

#include "overlays/area/shared/func_801F3928.h"

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
