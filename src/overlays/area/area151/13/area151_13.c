/* area151: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area151_13.h"
#include "menu/save_data.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

MATCH static void func_801F2C38(void) {
    s8* state;
    u8* src;
    u8* dest;
    s32 slot;
    s32 from;
    s32 index;
    s32 i;
    u32 id;
    u8  blank;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            if ((Area_CellGetCode(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y)) & BYTE_MASK) == 0xA1) {
                for (index = 0; index < 7; index++) {
                    if (g_GameArea.request_area_id == D_801F5338[index][0]) {
                        break;
                    }
                }
                UI_MessageStartArea((s16)D_801F5338[index][g_ScenarioState.scenario_id]);
            } else {
                blank = 0x5C;
                slot  = 0;
                from  = 0;
                dest  = (u8*)g_TextVariables;
                while (slot < 0xA0) {
                    id = D_801F5419[from];
                    if ((id & BYTE_MASK) == GAME_NONE) {
                        break;
                    }
                    if (g_SaveData.fish_best_catch[id & BYTE_MASK] != 0) {
                        if ((id & BYTE_MASK) == 0x16) {
                            src = D_801F5420;
                        } else {
                            src = Item_GetRecord(ITEM_CATEGORY_ITEM, (id + 0x38) & BYTE_MASK);
                        }
                        for (i = 0; i < 12; i++) {
                            dest[i] = src[i];
                        }
                    } else {
                        for (i = 11; i >= 0; i--) {
                            dest[i] = blank;
                        }
                    }
                    D_801490E4[slot] = 0;
                    slot += 32;
                    from++;
                    dest += 0x20;
                }
                UI_MessageStartArea(MSG_AREA151_TARGET_FISH_NOTICE);
            }
            g_GameStateIndex = GAME_REQUEST_MESSAGE;
            LOBU(g_SaveData.scene_event.step)++;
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

MATCH void func_801F2E5C(void) {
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

    D_801F542C[SELF(Actor)->header.mode]();
}
