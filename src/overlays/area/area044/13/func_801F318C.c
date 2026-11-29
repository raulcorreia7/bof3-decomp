#include "area044_13.h"

/* Starts a party actor walking along a facing; a member already bound to it catches up first. */
MATCH void func_801F318C(u8 facing, u8 actor_index) {
    Actor* actor;
    u8     i;
    s8     slot;
    s32    step_y;

    g_PartyActors[actor_index].vel.x = ((Offset2*)g_FacingStepOffsets)[facing].x >> 2;
    step_y                           = g_FacingStepY[facing * 2];
    g_PartyActors[actor_index].vel.z = 0;
    g_PartyActors[actor_index].timer = 0x20;
    g_PartyActors[actor_index].vel.y = step_y >> 2;
    for (i = 1; i < g_Game.party_size; i++) {
        SELF_SET(&g_Game.members[i]);
        slot = func_8014DE78() - 0x1E;
        if (slot != actor_index) {
            continue;
        }
        actor = SELF(Actor);
        if (actor->timer != 0) {
            actor->pos.x.fixed += actor->vel.x * actor->timer;
            actor->pos.y.fixed += actor->vel.y * actor->timer;
            actor->pos.z.fixed += actor->vel.z * actor->timer;
        }
        SELF(Actor)->vel.x       = g_PartyActors[actor_index].vel.x;
        SELF(Actor)->vel.y       = g_PartyActors[actor_index].vel.y;
        SELF(Actor)->vel.z       = g_PartyActors[actor_index].vel.z;
        SELF(Actor)->timer       = 0x20;
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->header.step = 1;
    }
}
