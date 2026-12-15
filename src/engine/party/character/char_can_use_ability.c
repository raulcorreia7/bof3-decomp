#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

typedef enum AbilityUseContext {
    ABILITY_USE_CONTEXT_ANY    = 0,
    ABILITY_USE_CONTEXT_FIELD  = 1,
    ABILITY_USE_CONTEXT_BATTLE = 2,
} AbilityUseContext;

/* Reports whether the character may use the ability in this context: 0 is locked. */
/* func_801AF5B0 */
MATCH u8 Char_CanUseAbility(s32 item_category, s32 character_index, s32 ability_type) {
    Ability* ability;
    u8       character;

    HOOK_FUNC(HOOK_FUNC_CHAR_CAN_USE_ABILITY, u8, item_category, character_index, ability_type);
    if ((u8)ability_type != 0) {
        ability = (Ability*)&g_Abilities[(u8)ability_type];
        switch ((u8)item_category) {
            case ABILITY_USE_CONTEXT_ANY:
                return 1;

            case ABILITY_USE_CONTEXT_FIELD:
                character = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][(u8)character_index]];
                if (g_SaveData.characters[character].ap < (u8)Char_AbilityGetCost(character, (u8)ability_type, 0)) {
                    return 0;
                }
                if ((ability->targeting_flags & ABILITY_USABLE_IN_FIELD) != 0) {
                    break;
                }
                return 0;

            case ABILITY_USE_CONTEXT_BATTLE:
                if (g_Game.members[(u8)character_index].chr.ap <
                    (u8)Char_AbilityGetCost((u8)character_index, (u8)ability_type, 1)) {
                    return 0;
                }
                if ((ability->targeting_flags & ABILITY_USABLE_IN_BATTLE) == 0) {
                    return 0;
                }
                if ((g_Game.members[(u8)character_index].chr.status & STATUS_SILENCED) != 0 &&
                    (LOH(ability->element) & (ABILITY_SILENCEABLE << 8)) != 0) {
                    return 0;
                }
                if ((u8)ability_type == ABILITY_DISEMBOWEL) {
                    /* FAKE: the loop weight lifts character_index over ability_type and the ability pointer in the allocator (s1, s2, s3); pure C best 20 rows. */
                    do {
                        do {
                            if (g_Game.members[(u8)character_index].chr.fatigue >= 5) {
                                return 0;
                            }
                        } while (0);
                    } while (0);
                }
                if ((u8)ability_type == ABILITY_BONEBREAK && LOW(g_SaveData.bonebreak_timer) != 0) {
                    return 0;
                }
                if ((u8)ability_type == ABILITY_CELERITY && LOW(g_SaveData.celerity_timer) != 0) {
                    return 0;
                }
                if ((u8)ability_type == ABILITY_TRUMP && g_Game.members[(u8)character_index].chr.ap != 0) {
                    return 0;
                }
                if ((u8)ability_type != ABILITY_ACCESSION || g_Battle.encounter != BATTLE_ENC_ELDER) {
                    return 1;
                }
                return 0;
        }
        return 1;
    }
    return 0;
}
