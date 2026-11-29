#include "battle_03.h"

/* The battle panels. Each panel has an (x, y) offset pair in D_801EAE94 and a
 * width in g_Battle.panel_widths; panels 0-4 are the queued battle panels and panels 5-6
 * the two entrance origins. g_Battle.panel_slot names the selected panel slot. */

/* draws the queued battle panels and the two entrance origins around (x, y), each quad sized by the
 * width of its own panel.
 */
/* func_801D7A40 */
MATCH void Battle_DrawPanels(s16 x, s16 y) {
    u8  panel_index;
    u8  panel_width;
    u8  shade;
    u8* entrance_widths;

    shade = 0;
    for (panel_index = 0; panel_index < BATTLE_PANEL_SLOT_COUNT; panel_index++) {
        if (panel_index != g_Battle.panel_slot) {
            shade = 0x80;
            /* Panels 2 and 3 use shade 0x40 instead of 0x80 while the battle
             * message slot's word at +0x128 has 0x2 set. */
            if ((panel_index == 0x2 || panel_index == 3) && (FIELD(s32, g_BattleMessageSlot, 0x128u) & 2)) {
                shade = 0x40;
            }
            panel_width = g_Battle.panel_widths[panel_index];
            UI_IconDrawCell(panel_index, x + s_BattlePanelOffsets[panel_index][0] - (panel_width >> 1), y + s_BattlePanelOffsets[panel_index][1] - (panel_width >> 1), panel_width + BATTLE_PANEL_SIZE,
                            panel_width + BATTLE_PANEL_SIZE, shade);
        }
    }
    if (g_Battle.panel_slot < BATTLE_PANEL_SLOT_COUNT) {
        shade = 0x80;
        if ((g_Battle.panel_slot == 0x2 || g_Battle.panel_slot == 3) && (FIELD(s32, g_BattleMessageSlot, 0x128u) & 2)) {
            shade = 0x40;
        }
    }
    panel_width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (panel_width == 0) {
        UI_IconDrawCell(g_Battle.panel_slot, x + s_BattlePanelOffsets[g_Battle.panel_slot][0], y + s_BattlePanelOffsets[g_Battle.panel_slot][1], BATTLE_PANEL_SIZE, BATTLE_PANEL_SIZE, shade);
    } else {
        Battle_DrawIcon(g_Battle.panel_slot, (x + s_BattlePanelOffsets[g_Battle.panel_slot][0] - (panel_width >> 1)), (y + s_BattlePanelOffsets[g_Battle.panel_slot][1] - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), shade);
    }
    /* The entrance origins are the panels after the queued ones, with their
     * offsets and widths in the same two tables; a battle quad's palette row
     * follows the panel index. */
    entrance_widths = g_Battle.panel_widths + BATTLE_PANEL_SLOT_COUNT;
    panel_width     = entrance_widths[0];
    if (panel_width != 0) {
        Battle_DrawIcon(BATTLE_PANEL_SLOT_COUNT, (x + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT][0] - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT][1] - (panel_width >> 1)), (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), 0x80);
    }
    entrance_widths++;
    panel_width = entrance_widths[0];
    if (panel_width != 0) {
        Battle_DrawIcon(BATTLE_PANEL_SLOT_COUNT + 1, (x + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT + 1][0] - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT + 1][1] - (panel_width >> 1)), (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), 0x80);
    }
}
