/* The toss task of an actor: run, start, launch and fall, and the linked offset run. */
#include "engine/game/00/game_00.h"

/* func_8019ADA4 */
/* Runs the toss mode of the current type 0x32 actor. */
MATCH void Actor_TossRun(void) {
    g_ActorTossModeHandlers[SELF(Actor)->header.mode]();
}

typedef struct GameRouteRequest {
    u8 flags;
    u8 pad_01[3];
    u8 rate;
    u8 pad_05[0x0B];
} GameRouteRequest;

/* func_8019ADE8 */
/* Puts the actor on the position of its source actor, faces it like the leader, starts its route move and launches it. */
MATCH void Actor_TossStart(void) {
    Actor*           actor;
    Actor*           work2;
    s32              z;
    GameRouteRequest request;

    SELF(Actor)->direction = g_Game.members[0].facing & 0x7;
    Area_SceneSelectRecord(0x18);
    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    Script_Select(8);
    actor                   = SELF(Actor);
    actor->pos.x.fixed      = g_Actors[actor->vars[3]].pos.x.fixed;
    actor->pos.y.fixed      = g_Actors[actor->vars[3]].pos.y.fixed;
    z                       = g_Actors[actor->vars[3]].pos.z.fixed;
    actor->tint.bytes.flags = 0;
    work2                   = SELF(Actor);
    actor->pos.z.fixed      = z;
    work2->tint.bytes.rgb.b = 0;
    work2->tint.bytes.rgb.g = 0;
    work2->tint.bytes.rgb.r = 0;
    request.rate            = 3;
    request.flags           = 0;
    Area_MoveActorRoute((ScriptState*)&request, SELF(Actor)->direction);
    Actor_TossLaunch();
}

/* func_8019AF1C */
/* Loads the rise speed and gravity of its toss arc when on the ground, then moves by its speeds under gravity. */
MATCH void Actor_TossLaunch(void) {
    Actor* work;
    s16    dist;

    dist = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    work = SELF(Actor);
    if (dist >= COORD_INT(work->pos.z) || (work->header.flags & ACTOR_FLAG_OFFSCREEN) || work->header.mode == 0) {
        work->vel.z   = s_ActorTossArcs[work->header.step].vz;
        work->gravity = s_ActorTossArcs[work->header.step].gravity;
        work->header.mode++;
    }
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= SELF(Actor)->gravity;
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019B024 */
/* Moves the actor up by its vertical speed under gravity until it is 0x80 above the ground or below it, with a sound. */
MATCH void Actor_TossFall(void) {
    Actor* work;
    s16    dist;
    s16    counter;
    s32    diff;

    dist    = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    counter = COORD_INT(SELF(Actor)->pos.z);
    if ((counter >= dist + 0x80) || (counter < dist) || (SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN)) {
        work = SELF(Actor);
        work->header.mode++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    }
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    diff               = SELF(Actor)->vel.z - SELF(Actor)->gravity;
    SELF(Actor)->vel.z = diff;
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019B0EC */
/* Frees the current actor. */
MATCH void Actor_ClearSelf(void) {
    Actor_Clear();
}

/* func_8019B10C */
MATCH void Actor_AnimOnceUpdate(void) {
    g_ActorAnimOnceModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019B150 */
MATCH void Actor_AnimOnceStart(void) {
    Actor* actor;
    s32    flag;

    flag = 1;
    Area_SceneSelectRecord(SELF(Actor)->script_section);

    SELF(Actor)->scale_flag = flag;

    SELF(Actor)->active_flags = 0;

    actor         = SELF(Actor);
    actor->mirror = (actor->vars[3] >> 7);

    Script_Select((SELF(Actor)->vars[3] & 0x7F));
    SELF(Actor)->header.mode = flag;
}

/* func_8019B1E8 */
MATCH void Actor_AnimOncePlay(void) {
    Actor* work;
    s32    count;
    u8     flag;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        ACTOR_COUNT_DOWN(SELF(Actor), count, timer);
        if ((count & BYTE_MASK) == 0) {
            SELF(Actor)->header.mode = 2;
        }
    }
    work = SELF(Actor);
    flag = work->option_flags;
    if ((flag != 0) && (flag == FIELD(u8, work, 0x58u))) {
        work->header.mode = 2;
    }
    Area_AddGridActor();
}

/* Per-slot column views over the 0x98-byte work records: the trailing padding carries the record stride so each column keeps its own field base. */
/* Column bases: +0x2E, +0x30 and +0x29 of every work record. */

/* func_8019B284 */
MATCH void Actor_LinkedOffsetRun(void) {
    Actor* work;
    u8     index;

    work  = SELF(Actor);
    index = work->param.value;
    if ((work->header.flags & ACTOR_FLAG_HIDDEN) == 0) {
        g_Actors[index].screen_x += work->screen_x;
        g_Actors[index].screen_y += work->screen_y;
        g_Actors[index].draw_layer = work->draw_layer;
    }
    if (!ACTOR_IN_USE(g_Actors[index])) {
        Actor_Clear();
    }
}
