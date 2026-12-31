/* FAKE: the area id read stays below the actor address; a plain read moves above it. */
#define FAKE_DECL_GAME_AREA_ID_VOLATILE
#include "engine/game/00/game_00.h"
#include "platform/bounds.h"

/* Claims the next actor slot, loads its scene record, and initializes its 16.16 position and ground height. */
#define ACTOR_SPAWN_RECORD_HEAD(script, x_int, x_half, y_int, y_half)                                             \
    slot = g_ScratchPad.cells.halves[0];                                                                          \
    if (slot >= ENTITY_MAX) {                                                                                     \
        return;                                                                                                   \
    }                                                                                                             \
    SELF_SET(&g_Actors[slot]);                                                                                    \
    GAME_WORK_AREA_PTR       = &g_Actors[slot];                                                                   \
    g_ScratchPad.cells.ray.y = (((script)[1] << 8) | (script)[2]);                                                \
    Actor_ResetMotion();                                                                                          \
    Area_SceneSelectRecord(g_ScratchPad.cells.ray.y);                                                             \
    SELF(Actor)->header.flags                          = ACTOR_FLAG_IN_USE;                                       \
    work                                               = SELF(Actor);                                             \
    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_x = work->pos.x.fixed =                                      \
        TO_COORD((script)[x_int]) | ((script)[x_half] != 0 ? COORD_HALF : 0);                                     \
    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_y = work->pos.y.fixed =                                      \
        TO_COORD((script)[y_int]) | ((script)[y_half] != 0 ? COORD_HALF : 0);                                     \
    g_Actors[g_ScratchPad.cells.halves[0]].best_dist_sq = 0;                                                      \
    COORD_INT(SELF(Actor)->pos.z)                       = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed)

/* Applies transparency/tint flags (preserving retail r/b/g store order), starts the facing script, and advances the slot counter. */
#define ACTOR_SPAWN_RECORD_TAIL(script)                           \
    if ((script)[3] & 0x80) {                                     \
        SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT; \
    }                                                             \
    SELF(Actor)->tint.rgb.r     = 0;                              \
    SELF(Actor)->tint.rgb.b     = 0;                              \
    SELF(Actor)->tint.rgb.g     = 0;                              \
    SELF(Actor)->tint.rgb.flags = (script)[3] & 0xF;              \
    Actor_StartFacingScript();                                    \
    g_ScratchPad.cells.halves[0]++

#define ACTOR_SPAWN_RECORD_BODY_HEAD(script)                                                               \
    SELF(Actor)->header.mode                                      = (script)[0xA];                         \
    SELF(Actor)->header.step                                      = (script)[0xC];                         \
    SELF(Actor)->direction                                        = (script)[0] & 0xF;                     \
    SELF(Actor)->vars[3]                                          = (script)[0] >> 4;                      \
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = (script)[4];                           \
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = (script)[5];                           \
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = ((script)[0xF] | ((script)[0xE] << 8))

#define ACTOR_SPAWN_RECORD_BODY_TAIL(script)                                 \
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode    = (script)[0xB];     \
    g_Actors[g_ScratchPad.cells.halves[0]].action_index = ACTOR_ACTION_NONE; \
    Actor_SetOptionFlags((script) + 0xD)

/* Spawns an actor in the next free slot from a scene script record. */
/* func_801A4D54 */
MATCH void Actor_SpawnFromRecord(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    ACTOR_SPAWN_RECORD_BODY_HEAD(script);
    g_Actors[g_ScratchPad.cells.halves[0]].script_index = script[0x10];
    ACTOR_SPAWN_RECORD_BODY_TAIL(script);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a type 1 setup record: Actor_SpawnFromRecord without the route row byte. */
/* func_801A50C0 */
MATCH void Actor_SpawnNoRoute(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    ACTOR_SPAWN_RECORD_BODY_HEAD(script);
    ACTOR_SPAWN_RECORD_BODY_TAIL(script);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a short type 8 setup record and marks the cells under it as solid. */
/* func_801A5400 */
MATCH void Actor_SpawnBlocker(u8* script) {
    Actor* coord_record;
    Actor* cell_record_a;
    Actor* slot_record;
    Actor* dist_record;
    Actor* flags_record;
    Actor* bits_record;
    Actor* cell_record_b;
    Actor* cell_record_c;
    s16    dist;
    u8*    data;
    s16*   counter;
    u16*   counter_words;

    counter       = (s16*)&g_ScratchPad;
    counter_words = (u16*)&g_ScratchPad;
    data          = script;
    if (g_ScratchPad.cells.halves[0] < ENTITY_MAX) {
        slot_record = &g_Actors[g_ScratchPad.cells.halves[0]];
        SELF_SET(slot_record);
        g_CurrentActor   = slot_record;
        counter_words[1] = data[0x2] | (data[0x1] << 8);
        Actor_ResetMotion();
        Area_SceneSelectRecord(counter_words[1]);
        SELF(Actor)->header.flags                          = ACTOR_FLAG_IN_USE;
        coord_record                                       = SELF(Actor);
        g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_x = coord_record->pos.x.fixed =
            TO_COORD(data[0x5]) | (data[0x4] != 0 ? COORD_HALF : 0);
        g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_y = coord_record->pos.y.fixed =
            TO_COORD(data[0x7]) | (data[0x6] != 0 ? COORD_HALF : 0);
        g_Actors[g_ScratchPad.cells.halves[0]].best_dist_sq = 0;
        dist                          = Area_HeightSample(coord_record->pos.x.fixed, coord_record->pos.y.fixed);
        dist_record                   = SELF(Actor);
        COORD_INT(dist_record->pos.z) = dist;
        dist_record->header.mode      = data[0x8];
        SELF(Actor)->header.step      = data[0xA];
        SELF(Actor)->direction        = data[0] & 0xF;
        SELF(Actor)->vars[3]          = data[0] >> 4;
        g_Actors[g_ScratchPad.cells.halves[0]].message_id   = 0xFFFF;
        g_Actors[g_ScratchPad.cells.halves[0]].move_mode    = data[0x9];
        g_Actors[g_ScratchPad.cells.halves[0]].action_index = ACTOR_ACTION_NONE;
        Actor_SetOptionFlags(data + 0xB);
        if (data[0x3] & 0x80) {
            flags_record = SELF(Actor);
            flags_record->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        }
        SELF(Actor)->tint.rgb.r     = 0;
        SELF(Actor)->tint.rgb.b     = 0;
        SELF(Actor)->tint.rgb.g     = 0;
        SELF(Actor)->tint.rgb.flags = data[0x3] & 0xF;
        bits_record                 = SELF(Actor);
        bits_record->mirror         = (bits_record->option_flags >> ACTOR_OPT_NO_SCRIPT_START) & 0x1;
        Script_Select(SELF(Actor)->direction);
        cell_record_a = SELF(Actor);
        Area_CellSetCode(COORD_INT(cell_record_a->pos.x), COORD_INT(cell_record_a->pos.y), AREA_CELL_SOLID);
        cell_record_b = SELF(Actor);
        if (COORD_FRAC(cell_record_b->pos.x) != 0) {
            Area_CellSetCode((s16)((u16)COORD_INT(cell_record_b->pos.x) + 1), COORD_INT(cell_record_b->pos.y),
                             AREA_CELL_SOLID);
        }
        if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1), AREA_CELL_SOLID);
        }
        cell_record_c = SELF(Actor);
        if ((COORD_FRAC(cell_record_c->pos.x) != 0) && (COORD_FRAC(cell_record_c->pos.y) != 0)) {
            Area_CellSetCode((s16)((u16)COORD_INT(cell_record_c->pos.x) + 1),
                             (s16)((u16)COORD_INT(cell_record_c->pos.y) + 1), AREA_CELL_SOLID);
        }
        g_ScratchPad.cells.halves[0]++;
    }
}

/* Spawns an actor from a type 2 setup record: Actor_SpawnFromRecord plus the attach actor and offset row bytes. */
/* func_801A57F0 */
MATCH void Actor_SpawnAttached(u8* script) {
    s32    coord_x;
    s32    coord_y;
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->header.mode = script[0xA];
    SELF(Actor)->header.step = script[0xC];
    SELF(Actor)->args[0]     = script[0x11];
    SELF(Actor)->args[1]     = script[0x12];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xF] | (script[0xE] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a type 3 setup record: Actor_SpawnFromRecord plus a voice flags byte. */
/* func_801A5B78 */
MATCH void Actor_SpawnVoiced(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->vars[3]         = script[0] >> 4;
    SELF(Actor)->direction       = script[0] & 0xF;
    SELF(Actor)->header.mode     = script[0xA];
    SELF(Actor)->header.step     = script[0xC];
    SELF(Actor)->voice_flags.raw = script[0x11];

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xF] | (script[0xE] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a type 4 setup record: byte 0x10 is the area action index, not a route row. */
/* func_801A5EFC */
MATCH void Actor_SpawnWithAction(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->header.mode = script[0xA];
    SELF(Actor)->header.step = script[0xC];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = script[0xF] | (script[0xE] << 8);
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = script[0x10];

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns a map actor from a type 7 setup record; its last byte is the entry id Battle_FindActorEntry matches. */
/* func_801A623C */
MATCH void Actor_SpawnBattleEntry(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 6, 5, 8, 7);
    SELF(Actor)->header.mode = script[9];
    SELF(Actor)->header.step = script[0xB];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[3];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xE] | (script[0xD] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0xF];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xA];
    g_Actors[g_ScratchPad.cells.halves[0]].fish_row               = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xC);

    SELF(Actor)->tint.rgb.r     = 0;
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.g     = 0;
    SELF(Actor)->tint.rgb.flags = 2;

    Actor_StartFacingScript();

    g_ScratchPad.cells.halves[0]++;
}

/* Spawns a party member actor from a scene script record. */
/* func_801A65A0 */
MATCH void Actor_SpawnPartyFromRecord(u8* script) {
    s16*   counter = (s16*)&g_ScratchPad;
    s16    slot;
    s32    coord_x;
    s32    coord_y;
    s16    dist;
    Actor* work;
    Actor* record;
    s32    slot_off;

    slot = *counter;
    if (slot < ENTITY_MAX) {
        SELF_SET(&g_Actors[slot]);
        g_CurrentActor = &g_Actors[slot];
        Actor_ResetMotion();
        Party_MemberLoadSprite(script[1], script[0xF]);
        SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;
        coord_x                   = TO_COORD(script[5]);
        slot_off                  = *counter * sizeof(Actor);
        work                      = SELF(Actor);
        if (script[4] != 0) {
            coord_x |= COORD_HALF;
        }
        work->pos.x.fixed              = coord_x;
        g_Actors[*counter].walk_dest_x = coord_x;
        /* FAKE: barrier pins the x store before the y loads. */
        FAKE_BARRIER();
        g_Actors[*counter].walk_dest_y = work->pos.y.fixed = TO_COORD(script[7]) | (script[6] != 0 ? COORD_HALF : 0);
        /* FAKE: forces the counter re-read before the next shadow store. */
        FAKE_BARRIER();
        g_Actors[*counter].best_dist_sq = 0;
        dist                            = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
        record                          = SELF(Actor);
        COORD_INT(record->pos.z)        = (u16)dist;
        record->header.mode             = script[8];

        SELF(Actor)->header.step                 = script[0xA];
        SELF(Actor)->direction                   = script[0] & 0xF;
        SELF(Actor)->vars[3]                     = script[0] >> 4;
        g_Actors[*counter].ext.bounds.half_width = script[2];
        /* FAKE: forces the counter re-read after the halfword member store. */
        FAKE_BARRIER();
        g_Actors[*counter].ext.bounds.half_height = script[3];
        /* FAKE: forces the counter re-read after the halfword member store. */
        FAKE_BARRIER();
        g_Actors[*counter].message_id = (u16)(script[0xD] | (script[0xC] << 8));
        /* FAKE: forces the counter re-read after the halfword member store. */
        FAKE_BARRIER();
        g_Actors[*counter].script_index = script[0xE];
        g_Actors[*counter].move_mode    = script[9];
        g_Actors[*counter].action_index = ACTOR_ACTION_NONE;
        Actor_SetOptionFlags((u8*)script + 0xB);
        SELF(Actor)->tint.rgb.r     = 0;
        SELF(Actor)->tint.rgb.b     = 0;
        SELF(Actor)->tint.rgb.g     = 0;
        SELF(Actor)->tint.rgb.flags = 2;
        Actor_StartFacingScript();
        *counter = (u16)(*counter + 1);
    }
}

/* Spawns an actor from a type 10 setup record that names its scene record by row index. */
/* func_801A68C0 */
MATCH void Actor_SpawnFromDefRow(u8* script) {
    s16*   counter = (s16*)&g_ScratchPad;
    s16    slot;
    sptr   tile;
    Actor* actors;
    Actor* work;
    s32    x;
    s32    y;
    u32    offset;

    slot = *counter;
    if (slot >= ENTITY_MAX) {
        return;
    }

    tile   = g_GameAreaId;
    offset = script[9] * sizeof(AreaDefRow);
    SELF_SET(&g_Actors[slot]);
    GAME_WORK_AREA_PTR = &g_Actors[slot];
    actors             = g_Actors;

    tile                   = (sptr)((AreaLoad*)g_AreaLoads[tile])->def_rows + offset;
    SELF(Actor)->direction = script[0] & 0xF;
    Actor_ResetMotion();
    SYS_InitScratchpad((u8*)tile);
    Actor_TurnRampClear(4);

    work = SELF(Actor);
    x    = TO_COORD(script[2]);
    if (script[1] != 0) {
        x |= COORD_HALF;
    }
    work->pos.x.fixed = x;
    y                 = TO_COORD(script[4]);
    if (script[3] != 0) {
        y |= COORD_HALF;
    }
    work->pos.y.fixed = y;

    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(work->pos.x.fixed, y);
    SELF(Actor)->header.mode      = script[5];
    SELF(Actor)->header.step      = script[7];
    SELF(Actor)->vars[3]          = script[0] >> 4;
    SELF(Actor)->gravity          = 0;
    SELF(Actor)->args[1]          = 0;
    SELF(Actor)->args[0]          = 0;
    SELF(Actor)->voice_flags.raw  = (u8)SELF(Actor)->range_54.table[2];

    actors[*counter].best_dist_sq  = 0;
    actors[*counter].walk_dest_y   = 0;
    g_Actors[*counter].walk_dest_x = 0;
    /* FAKE: forces the counter re-read after the word member store. */
    FAKE_BARRIER();
    g_Actors[*counter].script_index = script[0xA];
    g_Actors[*counter].move_mode    = script[6];
    g_Actors[*counter].message_id   = script[0xD] | (script[0xC] << 8);
    /* FAKE: forces the counter re-read after the halfword member store. */
    FAKE_BARRIER();
    g_Actors[*counter].action_index = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 8);

    SELF(Actor)->tint.delta.r   = -0x80;
    SELF(Actor)->tint.delta.b   = -0x80;
    SELF(Actor)->tint.delta.g   = -0x80;
    SELF(Actor)->tint.rgb.flags = 2;

    if (g_Actors[*counter].move_mode == 0) {
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0x10);
        if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
            Area_CellSetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y), 0x10);
        }
        if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0x10);
        }
        if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0)) {
            Area_CellSetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                             (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0x10);
        }
    }

    g_ScratchPad.cells.halves[0]++;
}

typedef struct SpawnScript {
    u8 dir_var;
    u8 x_half;
    u8 x_tile;
    u8 y_half;
    u8 y_tile;
    u8 mode;
    u8 move_mode;
    u8 step;
    u8 option_flags;
    u8 def_row;
    u8 script_index;
    u8 index;
    u8 message_id_hi;
    u8 message_id_lo;
} SpawnScript;

/* Spawns a party actor row from a type 11 setup record that names its scene record by row index. */
/* func_801A6C98 */
MATCH void Actor_SpawnPartyFromDefRow(u8* record) {
    u8*          script;
    SpawnScript* data;
    u8*          src;
    Actor*       work;
    u8*          shared;
    u32          x;
    u32          y;
    s32          off;
    u8           index;
    Actor*       tail;
    Actor*       entry;

    script = record;
    off    = script[9] * sizeof(AreaDefRow);
    SELF_SET(&g_PartyActors[SafeIndex(script[0xB], PARTY_ACTOR_COUNT, 0u)]);
    g_CurrentActor         = &g_PartyActors[SafeIndex(script[0xB], PARTY_ACTOR_COUNT, 0u)];
    src                    = (u8*)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->def_rows + off;
    SELF(Actor)->direction = script[0] & 0xF;

    Actor_ResetMotion();
    Actor_TurnRampClear(SafeIndex(script[0xB], PARTY_ACTOR_COUNT, 0u));
    SYS_InitScratchpad(src);

    x    = TO_COORD(script[2]);
    work = SELF(Actor);
    if (script[1] != 0) {
        x |= COORD_HALF;
    }
    work->pos.x.fixed = x;

    y = TO_COORD(script[4]);
    if (script[3] != 0) {
        y |= COORD_HALF;
    }
    work->pos.y.fixed             = y;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(work->pos.x.fixed, y);
    data                          = (SpawnScript*)script;

    work                     = SELF(Actor);
    work->header.mode        = data->mode;
    SELF(Actor)->header.step = data->step;
    SELF(Actor)->vars[3]     = (data->dir_var >> 4) - 1;
    tail                     = SELF(Actor);
    shared                   = tail->range_54.table;
    tail->gravity            = 0;
    tail->args[1]            = 0;
    tail->args[0]            = 0;
    tail->voice_flags.raw    = shared[2];

    index               = data->index;
    entry               = &g_PartyActors[SafeIndex(index, PARTY_ACTOR_COUNT, 0u)];
    entry->best_dist_sq = 0;
    entry->walk_dest_y  = 0;
    g_PartyActors[SafeIndex(index, PARTY_ACTOR_COUNT, 0u)].walk_dest_x        = 0;
    g_PartyActors[SafeIndex(data->index, PARTY_ACTOR_COUNT, 0u)].script_index = data->script_index;
    g_PartyActors[SafeIndex(data->index, PARTY_ACTOR_COUNT, 0u)].move_mode    = data->move_mode;
    g_PartyActors[SafeIndex(data->index, PARTY_ACTOR_COUNT, 0u)].message_id =
        (data->message_id_lo | (data->message_id_hi << 8));
    g_PartyActors[SafeIndex(data->index, PARTY_ACTOR_COUNT, 0u)].action_index = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags((u8*)data + 8);
    SELF(Actor)->tint.delta.r   = -0x80;
    SELF(Actor)->tint.delta.b   = -0x80;
    SELF(Actor)->tint.delta.g   = -0x80;
    SELF(Actor)->tint.rgb.flags = 2;
}

/* Spawns an actor from a type 5 setup record: attach bytes, no tint byte, tint flags fixed at 2. */
/* func_801A6F58 */
MATCH void Actor_SpawnAttachedFixedFlags(u8* script) {
    s16    slot;
    Actor* work;

    slot = g_ScratchPad.cells.halves[0];
    if (slot >= ENTITY_MAX) {
        return;
    }

    SELF_SET(&g_Actors[slot]);
    GAME_WORK_AREA_PTR = &g_Actors[slot];

    g_ScratchPad.cells.ray.y = ((script[1] << 8) | script[2]);

    Actor_ResetMotion();
    Area_SceneSelectRecord(g_ScratchPad.cells.ray.y);

    SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;

    work                                               = SELF(Actor);
    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_x = work->pos.x.fixed =
        TO_COORD(script[6]) | (script[5] != 0 ? COORD_HALF : 0);

    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_y = work->pos.y.fixed =
        TO_COORD(script[8]) | (script[7] != 0 ? COORD_HALF : 0);

    g_Actors[g_ScratchPad.cells.halves[0]].best_dist_sq = 0;

    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    SELF(Actor)->header.mode      = script[9];
    SELF(Actor)->header.step      = script[0xB];
    SELF(Actor)->direction        = script[0] & 0xF;
    SELF(Actor)->vars[3]          = script[0] >> 4;
    SELF(Actor)->args[0]          = script[0x10];
    SELF(Actor)->args[1]          = script[0x11];

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[3];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xE] | (script[0xD] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0xF];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xA];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xC);

    SELF(Actor)->tint.rgb.r     = 0;
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.g     = 0;
    SELF(Actor)->tint.rgb.flags = 2;

    Actor_StartFacingScript();

    g_ScratchPad.cells.halves[0]++;
}
