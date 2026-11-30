/* The fade action steps, the find display and the fade. */
#include "engine/game/00/game_00.h"

/* func_801AD90C */
MATCH void AreaAction_ShowFind(void) {
    u8     msgId;
    Actor* spad;

    spad = SELF(Actor);
    if (!ACTOR_IN_USE(g_SpawnedActors[spad->param.actor_slot])) {
        msgId = g_FindZenny[spad->work[1]];
        if (msgId != 0) {
            TEXT_Format(&g_TextVariables[0], D_80195F0C, msgId);
            UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
            g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_MESSAGE;
            SELF(Actor)->work[1]                    = 4U;
            return;
        }
        spad->work[1] = 5U;
    }
}

/* func_801AD9C4 */
MATCH void AreaAction_WaitMessageFade(void) {
    if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_MESSAGE) {
        return;
    }

    SELF(Actor)->work[1] = 5;
}

/* func_801AD9F0 */
MATCH void AreaAction_Fade(void) {
    Actor* self;
    Actor* area;
    s8     count;

    self  = SELF(Actor);
    count = self->tint.steps.delta.r;
    if (count == 0) {
        if ((self->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
            Script_DispatchSelector(self->direction);
        }
        area = (Actor*)GAME_WORK_AREA_PTR;
        area->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
        area          = SELF(Actor);
        area->work[1] = 0;
    } else {
        self->tint.steps.delta.r = (count + 0x10);
        self                     = SELF(Actor);
        self->tint.bytes.rgb.b   = (self->tint.bytes.rgb.b + 0x10);
        self                     = SELF(Actor);
        self->tint.bytes.rgb.g   = (self->tint.bytes.rgb.g + 0x10);
    }
}
