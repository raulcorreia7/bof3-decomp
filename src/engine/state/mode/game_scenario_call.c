/* The scenario call and the scene update. */
#include "engine/game/00/game_00.h"

/* Leader facing byte (D_80145E98 / g_Game.members[0].facing). */
#define PARTY_LEADER_FACING_ADDR 0x80145E98u

/* The scenario handler `call` (+0x10): the optional handler this unit belongs to (offsets +0x08/+0x0C carry its siblings, declared in Area_IsStepBlocked.c and Area_TestStepHooks.c). */

/* func_801A7A34 */
MATCH s32 Game_ScenarioCall(u16 handler_arg0, u16 handler_arg1) {
    Actor* saved;
    s8 (*handler)(s32 handler_arg0, s32 handler_arg1);
    s8 result;

    saved   = SELF(Actor);
    handler = g_ScenarioHandlers[g_ScenarioState.scenario_id]->call;
    result  = -1;
    if (handler != NULL) {
        result = handler(handler_arg0, handler_arg1);
    }
    if (result < 0) {
        result = Game_CallArea(handler_arg0, handler_arg1);
    } else {
        result = 1;
    }
    SELF_SET(saved);
    return result;
}

MATCH s8 func_801A7AD8(u8* entry, u8 count, u8 x, u8 y) {
    s32 i;
    s32 j;
    s32 type;
    u16 key;

    for (i = 0; i < count; i++, entry += 5) {
        key = LOHU(g_GameAreaId);
        for (j = entry[4] - 1; j >= 0; j--) {
            if (entry[0] != key) {
                break;
            }
            if (entry[3] & 0x80) {
                if (x != entry[1]) {
                    continue;
                }
                if (y == entry[2] + j) {
                    /* Own branch to the type test: jump2 would merge a continue. */
                    goto found;
                }
                continue;
            }
            if (x != entry[1] + j || y != entry[2]) {
                continue;
            }
        found:
            type = entry[3] & 0xF;
            /* The literal address reloads the work-row byte on every test; the g_Game.members[0].facing symbol is hoisted out of the loops by loop.c. */
            if (type == 8 || type == MEM(u8, PARTY_LEADER_FACING_ADDR)) {
                return i;
            }
            break;
        }
    }
    return -1;
}

/* func_801A7BF0 */
MATCH void Game_UpdateScene(void) {
    SYS_DISPATCH_BYTE(g_SceneStepHandlers, D_801448EA[0]);
}
