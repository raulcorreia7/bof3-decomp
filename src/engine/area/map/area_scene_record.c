/* The scene record select. */
#include "engine/slus/slus.h"

/* Copies the matching eight-byte selection record into the active scratch work record, including its paired palette bytes; returns true when the table has no matching id. */
/* FAKE: retail accesses the word at +0x70 whole; the member is the byte the entity rows use. */
/* func_8014DD3C */
MATCH bool Area_SceneSelectRecord(s32 wanted_id) {
    s32 i;
    u16 id;
    u32 mask;
    u8* count_ptr;
    /* FAKE: empty frame allocation. */
    u8  scratch[8];
    s32 palette_offset;
    u8* unused;
    s32 count;

    unused = scratch;
    i      = 0;
    count  = D_800E3800;
    if (count > 0) {
        wanted_id &= HALF_MASK;
        mask      = ~0xFF;
        count_ptr = (u8*)SCENE_TABLE_BASE;
        do {
            id = *(u16*)(g_SceneActorDefs + i * 8);
            if (id == wanted_id) {
                SELF(Actor)->sheet_page     = g_SceneActorDefs[i * 8 + 4];
                SELF(Actor)->sheet_row      = g_SceneActorDefs[i * 8 + 5];
                SELF(Actor)->clut_select    = *(u16*)(g_SceneActorDefs + i * 8 + 2);
                palette_offset              = id * 2;
                SELF(Actor)->palette_8bit   = g_SceneActorDefs[i * 8 + 6];
                SELF(Actor)->script_section = g_SceneActorDefs[i * 8 + 7];
                SELF(Actor)->voice_flags.raw &= mask;
                /* FAKE: non-const byte view of the flag table; a const read lets the address loads fold. */
                SELF(Actor)->voice_flags.raw = ((u8*)g_SceneFlagPairs)[palette_offset];
                SELF(Actor)->rotation        = ((u8*)g_SceneFlagPairs)[palette_offset + 1];
                return false;
            }
            i++;
        } while (i < *count_ptr);
    }
    return true;
}

/* func_8014DE78 */
MATCH s8 Area_FindOverlappingActor(void) {
    Actor* self;
    s32    range;
    s8     i;

    i    = 0;
    self = SELF(Actor);
#ifdef AVOID_UB
    /* Retail walks g_Actors[30] straight into the adjacent g_PartyActors[4] array. */
    for (; i < ACTOR_COUNT + PARTY_ACTOR_COUNT; i++) {
        Actor* candidate = (i < ACTOR_COUNT) ? &g_Actors[i] : &g_PartyActors[i - ACTOR_COUNT];
        if (!ACTOR_IN_USE(*candidate)) {
            continue;
        }
        if (!(candidate->active_flags & ACTOR_ACTIVE_READY)) {
            continue;
        }
        if (candidate->vars[3] != 0xA) {
            continue;
        }
        if (candidate == self) {
            continue;
        }
        if (candidate->range_54.table[3] & 0x10) {
            continue;
        }
        range = (s32)((u32)(s32)(s8)candidate->range_54.table[2] << 15);
        if (range < abs(self->pos.x.fixed - candidate->pos.x.fixed)) {
            continue;
        }
        if (range < abs(self->pos.y.fixed - candidate->pos.y.fixed)) {
            continue;
        }
        if (abs(COORD_INT(self->pos.z) - COORD_INT(candidate->pos.z)) < 769) {
            return i;
        }
    }
#else
    for (; i < 34; i++) {
        if (!ACTOR_IN_USE(g_Actors[i])) {
            continue;
        }
        if (!(g_Actors[i].active_flags & ACTOR_ACTIVE_READY)) {
            continue;
        }
        if (g_Actors[i].vars[3] != 0xA) {
            continue;
        }
        if (&g_Actors[i] == (Actor*)self) {
            continue;
        }
        if (g_Actors[i].range_54.table[3] & 0x10) {
            continue;
        }
        range = (s8)g_Actors[i].range_54.table[2] << 15;
        if (range < abs(self->pos.x.fixed - g_Actors[i].pos.x.fixed)) {
            continue;
        }
        if (range < abs(self->pos.y.fixed - g_Actors[i].pos.y.fixed)) {
            continue;
        }
        if (abs(COORD_INT(self->pos.z) - COORD_INT(g_Actors[i].pos.z)) < 769) {
            return i;
        }
    }
#endif
    return -1;
}
