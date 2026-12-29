/* The area walk run, its velocity and the scroll update. */
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

#define AREA_WALK_ACTOR                                                                                                \
    ((SELF(Actor) == (Actor*)&g_Game.members[0])                                                                       \
         ? 0                                                                                                           \
         : ((SELF(Actor) == (Actor*)&g_Game.members[1]) ? 1 : ((SELF(Actor) == (Actor*)&g_Game.members[2]) ? 2 : -1)))
#define AREA_WALK_FREE                                                                                          \
    (((g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) == 0) && ((g_Game.walk_flags & AREA_WALK_ENTRY_PENDING) == 0) && \
     (SELF(Actor)->header.mode == 1) && (g_Game.members[0].header.mode == 1))

/* The retail code never reads $a0-$a2; the slus caller's arguments are leftover register values kept in its prototype. */
/* func_801C24D0 */
MATCH void Area_RunWalk(void) {
    Area_SetWalkVelocity();
    if ((SELF(Actor)->vars[2] == 0) &&
        !((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE))) {
        Area_ScrollUpdateWalk();
    }
}

/* func_801C2538 */
MATCH void Area_SetWalkVelocity(void) {
    u8  rate;
    u32 step;
    s32 high;
    s32 pos_x;
    s32 pos_y;
    s16 result;

    rate = ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT,
                  HOOK_WALK_SPEED_INDEX(g_Game.current->u.field.counter.unsigned_value, AREA_WALK_ACTOR,
                                        (AREA_WALK_FREE) != 0),
                  0);
    if ((SELF(Actor)->direction == FACING_UP_RIGHT) || (SELF(Actor)->direction == FACING_DOWN_LEFT)) {
        step               = 0x20;
        SELF(Actor)->timer = step;
    } else {
        step               = 0x10;
        SELF(Actor)->timer = step;
    }
    SELF(Actor)->timer = DivSafe(SELF(Actor)->timer, rate & BYTE_MASK);
    if ((g_Game.flags & 0x1000) != 0) {
        SELF(Actor)->timer *= 2;
    }
    SELF(Actor)->vel.x = g_FacingOffsets[SELF(Actor)->direction].x * rate;
    high               = g_FacingOffsets[SELF(Actor)->direction].y * rate;
    SELF(Actor)->vel.y = high;
    pos_x              = SELF(Actor)->pos.x.fixed + SELF(Actor)->vel.x * SELF(Actor)->timer;
    pos_y              = SELF(Actor)->pos.y.fixed + high * SELF(Actor)->timer;
    result             = Area_HeightReadStep(pos_x, pos_y, SELF(Actor)->direction);
    if (g_ScratchPad.cells.bytes[0] != 0) {
        result = Area_HeightRead(pos_x, pos_y);
    }
    SELF(Actor)->vel.z = DivSafe(result - COORD_INT(SELF(Actor)->pos.z), SELF(Actor)->timer);
}

/* func_801C2710 */
MATCH void Area_ScrollUpdateWalk(void) {
    Actor* work;
    Actor* state;
    s32    product;
    u8     index;

    work = SELF(Actor);
    if ((work->direction == 2) || (work->direction == 6)) {
        g_AreaCameraSpeed = 4;
    } else {
        g_AreaCameraSpeed = 8;
    }
    index =
        HOOK_WALK_SPEED_INDEX(g_Game.current->u.field.counter.unsigned_value, AREA_WALK_ACTOR, (AREA_WALK_FREE) != 0);
    product                     = g_AreaCameraSpeed * ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT, index, 0);
    state                       = SELF(Actor);
    g_AreaCameraSpeed           = product;
    g_AreaCamera.scroll_x.fixed = state->pos.x.fixed + state->vel.x * state->timer;
    g_AreaCamera.scroll_y.fixed = state->pos.y.fixed + state->vel.y * state->timer;
    g_AreaCameraHeightDelta     = state->vel.z;
}

/* func_801C27E0 */
MATCH bool Area_StepFadeIn(s8 tuning_delta) {
    if (Area_StepTintUp(tuning_delta) & BYTE_MASK) {
        GFX_PaletteLoad(((SELF(Actor)->vars[2] << 6) + GAME_PALETTE_STAGE), 0);
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        ACTOR_CLEAR_TINT();
        SELF(Actor)->tint.rgb.flags = 0;
        return true;
    }
    return false;
}

/* func_801C2894 */
MATCH bool Area_StepTintUp(s8 tuning_delta) {
    /* FAKE: delta pinned to a2; retail keeps tuning_delta in a0 for block 1. */
    s8 next;

    if (SELF(Actor)->tint.delta.r != 0) {
        next                    = SELF(Actor)->tint.delta.r + tuning_delta;
        SELF(Actor)->tint.rgb.r = next;
        if (SELF(Actor)->tint.delta.r >= -0x3F) {
            SELF(Actor)->tint.delta.r = -0x40;
        }
    }
    if (SELF(Actor)->tint.delta.g != 0) {
        next                    = SELF(Actor)->tint.delta.g + tuning_delta;
        SELF(Actor)->tint.rgb.g = next;
        if (SELF(Actor)->tint.delta.g >= -0x3F) {
            SELF(Actor)->tint.delta.g = -0x40;
        }
    }
    if (SELF(Actor)->tint.delta.b != 0) {
        next                    = SELF(Actor)->tint.delta.b + tuning_delta;
        SELF(Actor)->tint.rgb.b = next;
        if (SELF(Actor)->tint.delta.b >= -0x3F) {
            SELF(Actor)->tint.delta.b = -0x40;
        }
    }
    return (SELF(Actor)->tint.raw & ~0xFF) == 0xC0C0C000;
}

/* func_801C29A0 */
MATCH bool Area_StepFadeOut(s8 tuning_delta) {
    s8  value;
    s16 next;

    value = SELF(Actor)->tint.delta.r;
    if (value != -0x80) {
        next = value - tuning_delta;
        if (next < -0x80) {
            SELF(Actor)->tint.delta.r = -0x80;
        } else {
            SELF(Actor)->tint.delta.r = next;
        }
    }

    value = SELF(Actor)->tint.delta.g;
    if (value != -0x80) {
        next = value - tuning_delta;
        if (next < -0x80) {
            SELF(Actor)->tint.delta.g = -0x80;
        } else {
            SELF(Actor)->tint.delta.g = next;
        }
    }

    value = SELF(Actor)->tint.delta.b;
    if (value != -0x80) {
        next = value - tuning_delta;
        if (next < -0x80) {
            SELF(Actor)->tint.delta.b = -0x80;
        } else {
            SELF(Actor)->tint.delta.b = next;
        }
    }

    return (SELF(Actor)->tint.raw & ~0xFF) == 0x80808000;
}
