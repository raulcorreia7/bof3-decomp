/* area169: code that recurs in other area overlays. */
#include "area169_13.h"
#include "menu/save_data.h"

#include "overlays/area/shared/Area_PlantPulseDraw.inc.c"

/* func_801F3524 */
MATCH void Area_ClearCellEventFlag(void) {
    if (g_GameArea.cell_type != 1) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 116);
    }
}

#include "overlays/area/shared/Area_FindTriggerBox.h"

MATCH static u8 func_801F355C(u8 member) {
    AREA_FIND_TRIGGER_BOX_FOR(member, D_801F3B9C, 2);
}

MATCH void func_801F3628(void) {
    PartyMember* saved;
    PartyMember* record;
    u32          index;
    s32          i;
    u8           bounds;
    u8           type;

    g_GameFlags &= 0xDFFF;
    saved = SELF(PartyMember);
    i     = 0;
    if (g_PartySize != 0) {
        do {
            index       = i & BYTE_MASK;
            record      = &g_Game.members[index];
            g_GameState = record;
            SELF_SET(record);
            if ((bounds = func_801F355C((u8)index)) == 0xFF) {
                if (((saved->param.vars >> index) & 1) != 0) {
                    saved->param.vars &= ~BIT(index);
                    g_AreaWalkFlags &= ~BIT(index);
                }
                goto next_record;
            }
            if (((saved->param.vars >> index) & 1) == 0) {
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {
                    goto next_record;
                }
                saved->param.vars |= BIT(index);
                g_AreaWalkFlags |= BIT(index);
                g_GameState->u.field.counter.unsigned_value = 2;
                SELF(PartyMember)->arg.count                = 0;
                SELF(PartyMember)->facing                   = D_801F3B9C[bounds].unk_04;
                Script_Request(SELF(PartyMember)->facing);
                goto next_record;
            }
            if (SELF(PartyMember)->arg.count == 0) {
                Area_SetWalkVelocity();
                if (index == 0) {
                    Area_ScrollUpdateWalk();
                }
            } else {
                type = D_801F3B9C[bounds].unk_04;
                if (SELF(PartyMember)->facing != type) {
                    SELF(PartyMember)->facing    = type;
                    SELF(PartyMember)->vars[0]   = -SELF(PartyMember)->vars[0];
                    SELF(PartyMember)->vars[1]   = -SELF(PartyMember)->vars[1];
                    SELF(PartyMember)->vars[2]   = -SELF(PartyMember)->vars[2];
                    SELF(PartyMember)->arg.count = 8 - SELF(PartyMember)->arg.count;
                }
            }
            Actor_MovementUpdate();
            SELF(PartyMember)->arg.count--;
            Script_AnimStepLoop();
            g_GameFlags |= 0x2000;
        next_record:
            i++;
        } while ((u32)(i & BYTE_MASK) < g_PartySize);
    }
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= 0xDFFF;
    }
    SELF_SET(saved);
}

MATCH void func_801F390C(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            UI_ModeSet(UI_MODE_WHITE_OUT);
            *state = 1;
            return;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
                Char_RebuildPartyStats();
                UI_ModeSet(UI_MODE_WHITE_IN);
                *state = 2;
            }
            return;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                MESSAGE_START_WAIT(MSG_AREA169_PARTY_HEALED);
                *state = 3;
            }
            return;
        case 3:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(state + 0x63C, 116);
                g_SaveData.scene_event.mode = 0;
                *state                      = 0;
            }
            break;
    }
}

/* func_801F3A28 */
MATCH static s32 Area_TestCellEventTrigger(void) {
    if (g_GameArea.cell_type == 1) {
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 116)) {
            Scene_StartEvent(0x2F, 0);
            return 1;
        }
    }
    return 0;
}
