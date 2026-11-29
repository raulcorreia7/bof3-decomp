#include "shop_00.h"

/* The ability cost is the sort key. Indexed at each use
 * so the symbol address rematerializes per access (no held base pointer).
 */

/* func_801E1C88 */
MATCH void Menu_SortAbilityStockByCostDescending(void) {
    u8* abilities;
    u8  i;
    u8  j;
    u8  cur;
    u8  nxt;

    Menu_PackAbilityStock();
    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = D_8014546C;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            cur = *abilities;
            if (cur != 0) {
                nxt = *(abilities + 1);
                if ((nxt != 0) && (g_Abilities[cur].cost < g_Abilities[nxt].cost)) {
                    Menu_SwapBytes_801E1BB8(abilities, abilities + 1);
                }
            }
            abilities++;
        }
    }
}
