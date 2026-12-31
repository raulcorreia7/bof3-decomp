#include "platform/bounds.h"
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

/* D_80195F44 */
AreaActionFadeStepHandlers g_AreaActionFadeStepHandlers = {
    AreaAction_RollFade, AreaAction_ShowFind,        AreaAction_ShowFind,
    AreaAction_ShowFind, AreaAction_WaitMessageFade, AreaAction_Fade,
};

/* func_801AD734 */
MATCH void AreaAction_RollFade(void) {
    Actor* work;
    u32    choice;
    s8     value;

    choice = RANDOM_MASK(0xF);
    if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector(((g_Game.members[0].facing ^ 0x4) & 0x7));
    }
    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    if ((LOBU(GAME_WORK_AREA_PTR->action_index) & 0x80) == 0) {
        LOBU(GAME_WORK_AREA_PTR->action_index) |= 0x80;
        switch ((u8)choice) {
            case 0:
            case 1:
            case 2:
            case 3:
                Actor_SpawnSceneActor(1);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_NONE;
                break;
            case 4:
            case 5:
            case 6:
                Actor_SpawnSceneActor(1);
                Party_AddZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 1, SOURCE_PICKUP), 0);
                Actor_SpawnToss((Actor*)GAME_WORK_AREA_PTR - g_Actors);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_SMALL_FIND;
                break;
            case 7:
                Actor_SpawnSceneActor(1);
                Party_AddZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 10, SOURCE_PICKUP), 0);
                Actor_SpawnToss((Actor*)GAME_WORK_AREA_PTR - g_Actors);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_LARGE_FIND;
                break;
            default:
                Actor_SpawnSceneActor(3);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_NONE;
                break;
        }
    } else {
        if (choice >= 8) {
            Actor_SpawnSceneActor(1);
        } else {
            Actor_SpawnSceneActor(3);
        }
        SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_NONE;
    }
    value            = -0x50;
    work             = SELF(Actor);
    work->tint.rgb.g = value;
    work->tint.rgb.b = value;
    work->tint.rgb.r = value;
}

/* The fade action steps, the find display and the fade. */

/* func_801AD90C */
MATCH void AreaAction_ShowFind(void) {
    u8     message_id;
    Actor* spad;

    spad = SELF(Actor);
    if (!(InBounds(spad->param.actor_slot, ACTOR_SLOT_COUNT) &&
          ACTOR_IN_USE(g_SpawnedActors[spad->param.actor_slot]))) {
        message_id = g_FindZenny[spad->vars[1]];
        if (message_id != 0) {
            TEXT_Format(&g_TextVariables[0], g_AreaActionFindFormat, message_id);
            UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
            g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_MESSAGE;
            SELF(Actor)->vars[1]                    = AREA_ACTION_FADE_STEP_MESSAGE;
            return;
        }
        spad->vars[1] = AREA_ACTION_FADE_STEP_FADE;
    }
}

/* func_801AD9C4 */
MATCH void AreaAction_WaitMessageFade(void) {
    if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_MESSAGE) {
        return;
    }

    SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_FADE;
}

/* func_801AD9F0 */
MATCH void AreaAction_Fade(void) {
    Actor* work;
    Actor* area;
    s8     count;

    work  = SELF(Actor);
    count = work->tint.delta.r;
    if (count == 0) {
        if ((work->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
            Script_DispatchSelector(work->direction);
        }
        area = (Actor*)GAME_WORK_AREA_PTR;
        area->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
        area          = SELF(Actor);
        area->vars[1] = AREA_ACTION_FADE_STEP_ROLL;
    } else {
        work->tint.delta.r = (count + 0x10);
        work               = SELF(Actor);
        work->tint.rgb.b   = (work->tint.rgb.b + 0x10);
        work               = SELF(Actor);
        work->tint.rgb.g   = (work->tint.rgb.g + 0x10);
    }
}
