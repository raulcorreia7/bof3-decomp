/* The enemy setup of a battle: the scripted encounter and the enemy init. */
#include "battle_15.h"

/* func_800ABBE0 */
MATCH void Battle_LoadScriptedEncounter(void) {
    Battle_LoadEncounterEnemies();
    CALL_GUEST(g_BattleLoadScriptedEncounterHandlers[g_Battle.encounter])();
}

/* func_800ABC28 */
MATCH static void Battle_DoNothing_800ABC28(void) {
}

/* func_800ABC30 */
MATCH void Battle_InitEnemies(void) {
    s32 loop_count;
    s32 count;

    loop_count           = 0;
    count                = 0;
    g_Battle.enemy_count = 0;
    do {
        if (D_801463DC[loop_count & BYTE_MASK].active != 0) {
            Battle_InitEnemy(count, D_801463DC[loop_count & BYTE_MASK].id, D_801463DC[loop_count & BYTE_MASK].pos.x,
                             D_801463DC[loop_count & BYTE_MASK].pos.y);
            count += 1;
        }
        loop_count += 1;
    } while ((loop_count & BYTE_MASK) < 8u);
    g_Battle.living_enemy_count = g_Battle.enemy_count;
}

/* D_800B5108 */
GuestCallback g_BattleLoadScriptedEncounterHandlers[56] = {
    GUEST_CELL(Battle_DoNothing_800ABC28),
    GUEST_CELL(func_800C1E50),
    GUEST_CELL(func_800C1D50),
    GUEST_CELL(func_800C1E3C),
    GUEST_CELL(func_800C1C0C),
    GUEST_CELL(func_800C1FB0),
    GUEST_CELL(func_800C234C),
    GUEST_CELL(func_800C1A0C),
    GUEST_CELL(func_800C1F9C),
    GUEST_CELL(func_800C2088),
    GUEST_CELL(func_800C2184),
    GUEST_CELL(func_800C2280),
    GUEST_CELL(func_800C1B68),
    GUEST_CELL(func_800C200C),
    GUEST_CELL(func_800C19E8),
    GUEST_CELL(func_800C18F0),
    GUEST_CELL(func_800C20D8),
    GUEST_CELL(func_800C19C4),
    GUEST_CELL(func_800C2114),
    GUEST_CELL(func_800C23F8),
    GUEST_CELL(func_800C26DC),
    GUEST_CELL(func_800C1AD0),
    GUEST_CELL(func_800C1A08),
    GUEST_CELL(func_800C1984),
    GUEST_CELL(func_800C19E8),
    GUEST_CELL(func_800C2184),
    GUEST_CELL(func_800C2710),
    GUEST_CELL(func_800C2B60),
    GUEST_CELL(func_800C1B40),
    GUEST_CELL(func_800C18F0),
    GUEST_CELL(func_800C19DC),
    GUEST_CELL(func_800C19C8),
    GUEST_CELL(func_800C19C8),
    GUEST_CELL(func_800C1D70),
    GUEST_CELL(func_800C1EA8),
    GUEST_CELL(func_800C1B4C),
    GUEST_CELL(func_800C1D78),
    GUEST_CELL(func_800C18FC),
    GUEST_CELL(func_800C1A34),
    GUEST_CELL(func_800C1F08),
    GUEST_CELL(func_800C19F4),
    GUEST_CELL(func_800C2340),
    GUEST_CELL(func_800C18FC),
    GUEST_CELL(func_800C1E0C),
    GUEST_CELL(func_800C1B7C),
    GUEST_CELL(func_800C19F4),
    GUEST_CELL(func_800C1A94),
    GUEST_CELL(func_800C1C70),
    GUEST_CELL(func_800C1AB0),
    GUEST_CELL(func_800C1A88),
    GUEST_CELL(func_800C1908),
    GUEST_CELL(func_800C1A14),
    GUEST_CELL(func_800C1B0C),
    GUEST_CELL(func_800C1A88),
    GUEST_CELL(func_800C1930),
    GUEST_CELL(func_800C24A0),
};
