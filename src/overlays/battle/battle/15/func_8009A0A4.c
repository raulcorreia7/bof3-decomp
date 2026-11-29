#include "battle_15.h"

MATCH void func_8009A0A4(void) {
    s32          buttons;
    u16          type_index;
    volatile u8* dest;
    u8           value;

    type_index = g_Game.members[BATTLE_ACTIVE_MEMBER->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 4;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 3;
        return;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (buttons & (PADLup | PADLdown)) {
        if (Item_GetFlags(type_index >> 8, type_index & BYTE_MASK) & ITEM_USABLE_MENU) {
            if (Battle_ReturnTrue() & BYTE_MASK) {
                g_BattleActorTurn->command.target = 0;
            } else {
                g_BattleActorTurn->command.target = Battle_TargetNext(0);
            }
            dest  = &g_Battle.ui_mode;
            value = *dest + 1;
            *dest = value;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    if ((buttons & PADLright) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (buttons & PADLleft) {
        g_BattleActorTurn->command.target = Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}
