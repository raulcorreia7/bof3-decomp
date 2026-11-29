#include "area094_13.h"

/* func_801F33B0 */
MATCH void Area_RhapalaGiveGuildBadge(void) {
    Item_VitalAdd(VITAL_ITEM_GUILD_BADGE);
    SYS_SetFlag(g_SceneFlags, 30);
}
