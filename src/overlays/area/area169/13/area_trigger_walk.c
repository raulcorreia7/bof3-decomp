/* area169: code that recurs in other area overlays. */
#include "area169_13.h"

MATCH void func_801F3404(void) {
    POLY_F4* prim;
    s32      mode;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, mode);
    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, 0, 0, SCREEN_WIDTH, 0, 0, SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT);
    setRGB0(prim, 0, 0x30, D_801F3AB0[SELF(Actor)->header.step] * 8);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_F4));
    if ((g_FrameCount & 7) == 0) {
        SELF(Actor)->header.step = (SELF(Actor)->header.step + 1) & 3;
    }
}

/* func_801F3524 */
MATCH static void Area_ClearCellEventFlag(void) {
    if (g_GameCellType != 1) {
        SYS_ClearFlag(g_SceneEventFlags, 116);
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
            index       = i & 0xFF;
            record      = &g_Game.members[index];
            g_GameState = record;
            SELF_SET(record);
            if ((bounds = func_801F355C((u8)index)) == 0xFF) {
                if (((saved->param.work >> index) & 1) != 0) {
                    saved->param.work &= ~BIT(index);
                    g_AreaWalkFlags &= ~BIT(index);
                }
                goto next_record;
            }
            if (((saved->param.work >> index) & 1) == 0) {
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {
                    goto next_record;
                }
                saved->param.work |= BIT(index);
                g_AreaWalkFlags |= BIT(index);
                g_GameState->u.field.counter.unsigned_value = 2;
                SELF(PartyMember)->arg.count                = 0;
                SELF(PartyMember)->facing                   = D_801F3B9C[bounds].unk_04;
                Script_Request(SELF(PartyMember)->facing);
                goto next_record;
            }
            if (SELF(PartyMember)->arg.count == 0) {
                func_801C2538();
                if (index == 0) {
                    func_801C2710();
                }
            } else {
                type = D_801F3B9C[bounds].unk_04;
                if (SELF(PartyMember)->facing != type) {
                    SELF(PartyMember)->facing    = type;
                    SELF(PartyMember)->work[0]   = -SELF(PartyMember)->work[0];
                    SELF(PartyMember)->work[1]   = -SELF(PartyMember)->work[1];
                    SELF(PartyMember)->work[2]   = -SELF(PartyMember)->work[2];
                    SELF(PartyMember)->arg.count = 8 - SELF(PartyMember)->arg.count;
                }
            }
            func_801B0DFC();
            SELF(PartyMember)->arg.count--;
            Script_AnimStepLoop();
            g_GameFlags |= 0x2000;
        next_record:
            i++;
        } while ((u32)(i & 0xFF) < g_PartySize);
    }
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= 0xDFFF;
    }
    SELF_SET(saved);
}

MATCH void func_801F390C(void) {
    s8* state;

    state = &g_SceneEventState.step;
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
                g_SceneEventState.mode = 0;
                *state                 = 0;
            }
            break;
    }
}

/* func_801F3A28 */
MATCH static s32 Area_TestCellEventTrigger(void) {
    if (g_GameCellType == 1) {
        if (!SYS_TestFlag(g_SceneEventFlags, 116)) {
            Scene_StartEvent(0x2F, 0);
            return 1;
        }
    }
    return 0;
}
