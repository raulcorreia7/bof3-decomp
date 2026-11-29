#include "area102_13.h"

/* Points the game at the party member each of the two cells behind the actor
 * holds, applies that member's status change, then advances the step timer. */
MATCH void func_801F3490(void) {
    Actor*       work;
    PartyMember* member;
    Actor*       saved;
    s8           index;
    u8           result;
    s32          i;
    s32          x;
    s32          y;

    for (i = 0; i < 2; i++) {
        work  = SELF(Actor);
        x     = work->pos.x.fixed + (i + 1) * (work->vel.x << 16);
        y     = work->pos.y.fixed + (i + 1) * (work->vel.y << 16);
        index = Game_GetPartySize(x, y, 0);
        if (index < 0) {
            continue;
        }
        member      = &g_Game.members[index];
        saved       = SELF(Actor);
        g_GameState = member;
        SELF_SET(member);
        result = Char_CountEquipped(g_GameState->character_index, EQUIP_GROUP_ACCESSORY, 8);
        if (result == 0) {
            if ((g_Characters[g_GameState->character_index].status & 0x20) == 0) {
                Party_FlashDamage(PARTY_DAMAGE_COLOR_YELLOW);
            }
            Party_FloorDamageApply(5);
        }
        SELF_SET(saved);
    }
    func_801F36B4(7);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 0x1F) {
        SELF(Actor)->timer = 0x1F;
        SELF(Actor)->header.step++;
    }
}
