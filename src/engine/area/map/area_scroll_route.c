/* The scroll route start and the entity callback. */
#include "engine/game/00/game_00.h"

typedef struct AreaScrollRouteRecord {
    u8 flags;
    u8 route_id;
} AreaScrollRouteRecord;

ASSERT_SIZE(AreaScrollRouteRecord, 0x02);

typedef struct AreaEntityCallbackRecord {
    u8 pad_00;
    u8 mode;
    u8 value_hi;
    u8 value_lo;
} AreaEntityCallbackRecord;

ASSERT_SIZE(AreaEntityCallbackRecord, 0x04);

/* func_801A72B0 */
/* Starts the scroll route a type 0xC record selects. */
/* func_801A72B0 */
MATCH void Area_ScrollInitRoute(void* packed_selector) {
    AreaScrollRouteRecord* rec = (AreaScrollRouteRecord*)packed_selector;

    g_ScrollActor.base.vars[3] = (rec->flags >> 4);
    FAKE_CALL_AS(Area_ScrollStartRoute, void, (u8))(rec->route_id);
}

/* func_801A72E8 */
/* Sets the current entity callback or its word 0x7C from a type 0xD record. */
/* func_801A72E8 */
MATCH void Area_SetEntityCallback(void* selector) {
    if (((AreaEntityCallbackRecord*)selector)->mode != 0) {
        g_CurrentActor->callback_index = ((AreaEntityCallbackRecord*)selector)->value_lo;
        return;
    }
    g_CurrentActor->message_id =
        (((AreaEntityCallbackRecord*)selector)->value_lo | (((AreaEntityCallbackRecord*)selector)->value_hi << 8));
}
