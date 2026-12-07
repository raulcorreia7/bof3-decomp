/* The world map region lookup and steps, the clouds and the map actors. */
#include "engine/game/00/game_00.h"

/* returns the index of the handler row of g_GameAreaId, or WORLD_MAP_REGION_COUNT when no row matches. */
/* func_8019A194 */
MATCH u8 WorldMap_FindRegion(void) {
    s32 count;
    s32 offset;
    u16 current;

    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        count = 0;
    } while (0);
    current = g_GameArea.area_id;
    offset  = 0;
loop:
    if (current != D_801C7F74[offset]) {
        count += 1;
        offset += 0x1C;
        if (count < WORLD_MAP_REGION_COUNT) {
            goto loop;
        }
    }
    return count;
}

/* func_8019A1D4 */
MATCH WorldMapPoint* WorldMap_GetPoints(void) {
    return g_WorldMapRegions[WorldMap_FindRegion() & BYTE_MASK].map_points;
}

/* func_8019A210 */
MATCH void WorldMap_StepWalk(void) {
    g_WorldMapRegions[WorldMap_FindRegion()].walk();
}

/* func_8019A258 */
MATCH void WorldMap_StepEntry(void) {
    g_WorldMapRegions[WorldMap_FindRegion()].entry();
}

/* func_8019A2A0 */
MATCH void WorldMap_StepFlock(void) {
    g_WorldMapRegions[WorldMap_FindRegion()].flock();
}

/* func_8019A2E8 */
MATCH void WorldMap_StepScript(void) {
    g_WorldMapRegions[WorldMap_FindRegion() & BYTE_MASK].script();
}

MATCH void func_8019A330(void) {
    if (LOHU(g_GameArea.area_id) == AREA_ID_TIDAL_CAVES_ENTRANCE) {
        func_801F53D4();
        return;
    }
    func_801F5918();
}

/* func_8019A370 */
MATCH void WorldMap_DrawClouds(void) {
    g_WorldMapRegions[WorldMap_FindRegion() & BYTE_MASK].clouds();
}

/* func_8019A3B8 */
MATCH void Actor_ScreenSpriteUpdate(void) {
    g_ActorScreenSpriteModeHandlers[SELF(Actor)->header.mode]();
}

/* The retail leaves the work pointer in $a1 at this call. */

/* FAKE: retail reads the screen origin as unsigned halfwords (lhu). */
/* func_8019A3FC */
MATCH void Actor_ScreenSpriteStart(void) {
    Actor* work;
    Actor* other;
    Actor* ptr;
    s32    delta;
    s32    total;

    Area_SceneSelectRecord(0x18);

    ptr             = SELF(Actor);
    ptr->scale_flag = 0;

    work               = SELF(Actor);
    delta              = work->vel.x;
    total              = work->screen_x + delta;
    delta              = work->vel.y;
    work->active_flags = 0;
    work->screen_x     = total;
    total              = (u16)work->screen_y;
    other              = SELF(Actor);
    work->screen_y     = (total - delta);
    other->mirror      = 0;

    work             = SELF(Actor);
    work->draw_layer = 2;

    if (SELF(Actor)->vars[3] == 3) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        work                     = SELF(Actor);
        work->tint.bytes.flags   = 1;
        work                     = SELF(Actor);
        work->tint.steps.delta.b = -8;
        work->tint.steps.delta.g = -8;
        work->tint.steps.delta.r = -8;
        work                     = SELF(Actor);
        work->timer              = 20;
    } else {
        SELF(Actor)->tint.bytes.flags = 0;
        ptr                           = SELF(Actor);
        ptr->tint.bytes.rgb.b         = 0;
        ptr->tint.bytes.rgb.g         = 0;
        ptr->tint.bytes.rgb.r         = 0;
        work                          = SELF(Actor);
        work->timer                   = 16;
    }

    ((void (*)(u8, Actor*))Script_Select)(s_ActorScreenSpriteScripts[SELF(Actor)->vars[3]], other);

    SELF(Actor)->header.mode = 1;
}

/* func_8019A53C */
MATCH void Actor_ScreenSpriteTypeUpdate(void) {
    g_ActorScreenSpriteTypeHandlers[SELF(Actor)->vars[3]]();
}

/* func_8019A580 */
MATCH void Actor_ScreenSpriteBlink(void) {
    Actor* work;
    Actor* next;

    work = SELF(Actor);
    work->timer--;
    next = SELF(Actor);
    if (next->timer == 0) {
        next->header.mode++;
        return;
    }
    Script_AnimStepLoop();
    next = SELF(Actor);
    if ((next->timer & 0x4) != 0) {
        if (next->vars[2] == 6) {
            Area_AddActor();
            return;
        }
        Area_AddGridActor();
    }
}

/* func_8019A630 */
MATCH void Actor_ScreenSpritePlayOnce(void) {
    Actor* work;
    Actor* next;

    if (Script_AnimStepOnce() != 0u) {
        work = SELF(Actor);
        work->header.mode++;
    }

    next = SELF(Actor);
    if (next->vars[2] == 6) {
        Area_AddActor();
        return;
    }
    Area_AddGridActor();
}

/* func_8019A6AC */
MATCH void Actor_ScreenSpriteFade(void) {
    Actor* actor;

    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode++;
        return;
    }
    SELF(Actor)->tint.bytes.rgb.r -= 6;
    SELF(Actor)->tint.bytes.rgb.g -= 6;
    SELF(Actor)->tint.bytes.rgb.b -= 6;
    Script_AnimStepLoop();
    actor = SELF(Actor);
    if (actor->vars[2] == 6) {
        if ((actor->timer & 0x1) != 0) {
            actor->screen_y++;
        }
        Area_AddActor();
    } else {
        if ((actor->timer & 0x1) != 0) {
            actor->vel.y--;
        }
        Area_AddGridActor();
    }
}

/* func_8019A7D4 */
MATCH void Actor_ScreenSpriteEnd(void) {
    Actor* work;

    work                   = SELF(Actor);
    work->tint.bytes.rgb.b = 0;
    work->tint.bytes.rgb.g = 0;
    work->tint.bytes.rgb.r = 0;
    Actor_Clear();
}

/* func_8019A804 */
MATCH void Actor_ScreenSpriteDriftUpdate(void) {
    g_ActorScreenSpriteDriftModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019A848 */
MATCH void Actor_ScreenSpriteDriftTypeUpdate(void) {
    Actor* work;

    g_ActorScreenSpriteDriftTypeHandlers[SELF(Actor)->vars[3]]();

    work = SELF(Actor);
    work->screen_x += work->vel.x;
    work->screen_y -= work->vel.y;
}
