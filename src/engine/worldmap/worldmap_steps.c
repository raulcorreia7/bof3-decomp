/* The world map region lookup and steps, the clouds and the map actors. */
#include "engine/game/00/game_00.h"

/* returns the index of the handler row of g_GameAreaId, or WORLD_MAP_REGION_COUNT when no row matches. */
MATCH u8 WorldMap_FindRegion(void) {
    s32 count;
    s32 offset;
    u16 current;

    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        count = 0;
    } while (0);
    current = g_GameAreaId;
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

MATCH void WorldMap_StepWalk(void) {
    g_WorldMapRegions[WorldMap_FindRegion()].walk();
}

MATCH void WorldMap_StepEntry(void) {
    g_WorldMapRegions[WorldMap_FindRegion()].entry();
}

MATCH void WorldMap_StepFlock(void) {
    g_WorldMapRegions[WorldMap_FindRegion()].flock();
}

MATCH void WorldMap_StepScript(void) {
    g_WorldMapRegions[WorldMap_FindRegion() & BYTE_MASK].script();
}

MATCH void func_8019A330(void) {
    if (LOHU(g_GameAreaId) == AREA_ID_TIDAL_CAVES_ENTRANCE) {
        func_801F53D4();
        return;
    }
    func_801F5918();
}

MATCH void WorldMap_DrawClouds(void) {
    g_WorldMapRegions[WorldMap_FindRegion() & BYTE_MASK].clouds();
}

MATCH void Actor_ScreenSpriteRun(void) {
    g_ActorScreenSpriteModeHandlers[SELF(Actor)->header.mode]();
}

/* The retail leaves the work pointer in $a1 at this call. */

/* FAKE: retail reads the screen origin as unsigned halfwords (lhu). */
MATCH void Actor_ScreenSpriteStart(void) {
    Actor* self;
    Actor* other;
    Actor* ptr;
    s32    delta;
    s32    total;

    Area_SceneSelectRecord(0x18);

    ptr         = SELF(Actor);
    ptr->unk_48 = 0;

    self               = SELF(Actor);
    delta              = self->vel.x;
    total              = self->screen_x + delta;
    delta              = self->vel.y;
    self->active_flags = 0;
    self->screen_x     = total;
    total              = (u16)self->screen_y;
    other              = SELF(Actor);
    self->screen_y     = (total - delta);
    other->mirror      = 0;

    self             = SELF(Actor);
    self->draw_layer = 2;

    if (SELF(Actor)->work[3] == 3) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        self                     = SELF(Actor);
        self->tint.bytes.flags   = 1;
        self                     = SELF(Actor);
        self->tint.steps.delta.b = -8;
        self->tint.steps.delta.g = -8;
        self->tint.steps.delta.r = -8;
        self                     = SELF(Actor);
        self->timer              = 20;
    } else {
        SELF(Actor)->tint.bytes.flags = 0;
        ptr                           = SELF(Actor);
        ptr->tint.bytes.rgb.b         = 0;
        ptr->tint.bytes.rgb.g         = 0;
        ptr->tint.bytes.rgb.r         = 0;
        self                          = SELF(Actor);
        self->timer                   = 16;
    }

    ((void (*)(u8, Actor*))Script_Select)(s_ActorScreenSpriteScripts[SELF(Actor)->work[3]], other);

    SELF(Actor)->header.mode = 1;
}

MATCH void Actor_ScreenSpriteTypeRun(void) {
    g_ActorScreenSpriteTypeHandlers[SELF(Actor)->work[3]]();
}

MATCH void Actor_ScreenSpriteBlink(void) {
    Actor* self;
    Actor* next;

    self = SELF(Actor);
    self->timer--;
    next = SELF(Actor);
    if (next->timer == 0) {
        next->header.mode++;
        return;
    }
    Script_AnimStepLoop();
    next = SELF(Actor);
    if ((next->timer & 0x4) != 0) {
        if (next->work[2] == 6) {
            Area_AddActor();
            return;
        }
        Area_AddGridActor();
    }
}

MATCH void Actor_ScreenSpritePlayOnce(void) {
    Actor* self;
    Actor* next;

    if (Script_AnimStepOnce() != 0u) {
        self = SELF(Actor);
        self->header.mode++;
    }

    next = SELF(Actor);
    if (next->work[2] == 6) {
        Area_AddActor();
        return;
    }
    Area_AddGridActor();
}

MATCH void Actor_ScreenSpriteFade(void) {
    Actor* self;

    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode++;
        return;
    }
    SELF(Actor)->tint.bytes.rgb.r -= 6;
    SELF(Actor)->tint.bytes.rgb.g -= 6;
    SELF(Actor)->tint.bytes.rgb.b -= 6;
    Script_AnimStepLoop();
    self = SELF(Actor);
    if (self->work[2] == 6) {
        if ((self->timer & 0x1) != 0) {
            self->screen_y++;
        }
        Area_AddActor();
    } else {
        if ((self->timer & 0x1) != 0) {
            self->vel.y--;
        }
        Area_AddGridActor();
    }
}

MATCH void Actor_ScreenSpriteEnd(void) {
    Actor* self;

    self                   = SELF(Actor);
    self->tint.bytes.rgb.b = 0;
    self->tint.bytes.rgb.g = 0;
    self->tint.bytes.rgb.r = 0;
    Actor_Clear();
}

MATCH void Actor_ScreenSpriteDriftRun(void) {
    g_ActorScreenSpriteDriftModeHandlers[SELF(Actor)->header.mode]();
}

MATCH void Actor_ScreenSpriteDriftTypeRun(void) {
    Actor* self;

    g_ActorScreenSpriteDriftTypeHandlers[SELF(Actor)->work[3]]();

    self = SELF(Actor);
    self->screen_x += self->vel.x;
    self->screen_y -= self->vel.y;
}
