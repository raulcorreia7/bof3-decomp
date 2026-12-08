/* The enemy setup of a battle: the scripted encounter and the enemy init. */
#include "battle_15.h"

/* func_800ABBE0 */
MATCH void Battle_LoadScriptedEncounter(void) {
    Battle_LoadEncounterEnemies();
    g_BattleLoadScriptedEncounterHandlers[g_Battle.encounter]();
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
Callback g_BattleLoadScriptedEncounterHandlers[56] = {
    (Callback)(uptr)0x800ABC28, (Callback)(uptr)0x800C1E50, (Callback)(uptr)0x800C1D50, (Callback)(uptr)0x800C1E3C,
    (Callback)(uptr)0x800C1C0C, (Callback)(uptr)0x800C1FB0, (Callback)(uptr)0x800C234C, (Callback)(uptr)0x800C1A0C,
    (Callback)(uptr)0x800C1F9C, (Callback)(uptr)0x800C2088, (Callback)(uptr)0x800C2184, (Callback)(uptr)0x800C2280,
    (Callback)(uptr)0x800C1B68, (Callback)(uptr)0x800C200C, (Callback)(uptr)0x800C19E8, (Callback)(uptr)0x800C18F0,
    (Callback)(uptr)0x800C20D8, (Callback)(uptr)0x800C19C4, (Callback)(uptr)0x800C2114, (Callback)(uptr)0x800C23F8,
    (Callback)(uptr)0x800C26DC, (Callback)(uptr)0x800C1AD0, (Callback)(uptr)0x800C1A08, (Callback)(uptr)0x800C1984,
    (Callback)(uptr)0x800C19E8, (Callback)(uptr)0x800C2184, (Callback)(uptr)0x800C2710, (Callback)(uptr)0x800C2B60,
    (Callback)(uptr)0x800C1B40, (Callback)(uptr)0x800C18F0, (Callback)(uptr)0x800C19DC, (Callback)(uptr)0x800C19C8,
    (Callback)(uptr)0x800C19C8, (Callback)(uptr)0x800C1D70, (Callback)(uptr)0x800C1EA8, (Callback)(uptr)0x800C1B4C,
    (Callback)(uptr)0x800C1D78, (Callback)(uptr)0x800C18FC, (Callback)(uptr)0x800C1A34, (Callback)(uptr)0x800C1F08,
    (Callback)(uptr)0x800C19F4, (Callback)(uptr)0x800C2340, (Callback)(uptr)0x800C18FC, (Callback)(uptr)0x800C1E0C,
    (Callback)(uptr)0x800C1B7C, (Callback)(uptr)0x800C19F4, (Callback)(uptr)0x800C1A94, (Callback)(uptr)0x800C1C70,
    (Callback)(uptr)0x800C1AB0, (Callback)(uptr)0x800C1A88, (Callback)(uptr)0x800C1908, (Callback)(uptr)0x800C1A14,
    (Callback)(uptr)0x800C1B0C, (Callback)(uptr)0x800C1A88, (Callback)(uptr)0x800C1930, (Callback)(uptr)0x800C24A0,
};
