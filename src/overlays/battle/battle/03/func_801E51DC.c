#include "battle_03.h"

/* primes the active work area's sprite type, counts the shared panel
 * timer down and raises its pending bit on expiry, then queues the work area's
 * step and closes the sequence.
 */
MATCH void func_801E51DC(void) {
    volatile u8* timer;
    u8           count;

    Battle_CancelTurn(SELF(PartyMember)->slot);
    timer  = &g_Battle.living_enemy_count;
    count  = *timer - 1;
    *timer = count;
    if ((count & BYTE_MASK) == 0) {
        g_BattleResult |= BATTLE_RESULT_VICTORY;
    }
    GFX_PaletteFreeFadeTarget(SELF(void));
    Battle_ClearSlotPending(SELF(PartyMember)->slot);
    g_BattleMessageState = 2;
    Battle_ClearEventSlots();
    func_800ACFF4();
}
