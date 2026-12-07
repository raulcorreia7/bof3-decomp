/* The scroll route start and the entity callback. */
#include "engine/game/00/game_00.h"

/* func_801A72B0 */
/* Starts the scroll route a type 0xC record selects. */
/* func_801A72B0 */
MATCH void Area_ScrollInitRoute(void* packed_selector) {
    D_80143F4E = (FIELD(u8, packed_selector, 0x0u) >> 4);
    ((void (*)(u8))Area_ScrollStartRoute)(FIELD(u8, packed_selector, 0x1u));
}

/* func_801A72E8 */
/* Sets the current entity callback or its word 0x7C from a type 0xD record. */
/* func_801A72E8 */
MATCH void Area_SetEntityCallback(void* selector) {
    if (FIELD(u8, selector, 0x1u) != 0) {
        g_CurrentActor->callback_index = FIELD(u8, selector, 0x3u);
        return;
    }
    g_CurrentActor->unk_7C = (FIELD(u8, selector, 0x3u) | (FIELD(u8, selector, 0x2u) << 8));
}
