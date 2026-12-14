/* The character, stat, equipment and portrait windows the menu overlays share. */
#include "start_08.h"
#include "hooks/gameplay.h"

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCharacterWindow.inc.c"

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawStatPanels.inc.c"

#include "overlays/menu/shared/Menu_DrawExperienceWindow.inc.c"

/* func_801DC150 */
MATCH void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag){
    MENU_DRAW_EXPERIENCE_WINDOW(g_MenuLabelExp, g_MenuLabelNext, g_MenuExperienceSprites)}
/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCursorFrame.inc.c"

/* Start-panel sprite atlas records: u, v, clut x, clut y (4-byte stride). */
#include "shared/Menu_DrawPortrait.inc.c"

#include "overlays/menu/shared/Menu_DrawPortraitLine.inc.c"

/* func_801DCDB8 */
#include "overlays/menu/shared/Menu_DrawEquipmentRows.inc.c"

/* func_801DCDB8 */

/* func_801DD618 */
MATCH void Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade) {
    UI_DrawPanelIcon(icon_x, icon_y, icon_u, icon_v, icon_clut, icon_shade);
}

#include "overlays/menu/shared/Menu_DrawCommandWindows.inc.c"

#include "overlays/menu/shared/Char_GetExpForLevel.inc.c"

#include "overlays/menu/shared/Char_GetExpProgress.inc.c"

#include "shared/Menu_DrawHeaderBar.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipCompare.inc.c"
