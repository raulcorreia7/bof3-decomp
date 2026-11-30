/* The shatter shards, the dust puffs and the effect actors drawn with them. */
#include "engine/game/00/game_00.h"

/* func_8019D648 */
/* Builds the 24 shards of a broken model from its quads. */
MATCH void Actor_ShatterBuildShards(void) {
    s32 args[3];
    s32 count;
    /* FAKE: retail keeps the source row in s1. */
    FAKE_REG(s16*, src, "s1");
    u16* base;
    u16* dst;
    /* FAKE: retail keeps the auxiliary base in s0. */
    FAKE_REG(u16*, aux, "s0");
    s32  row;
    u16* current;
    s16* dst_next;
    s16* out;

    dst  = MEM_PTR(u16, AREA_WORK);
    row  = 0;
    base = (u16*)SELF(Actor)->script;
    aux  = MEM_PTR(u16, 0x800E4814u);
    src  = (s16*)(base + 12);
    do {
        *dst    = ((src[-11] + src[-8] + src[-5] + src[-2]) >> 2);
        aux[-9] = ((src[-10] + src[-7] + src[-4] + src[-1]) >> 2);
        current     = base + 1;
        count   = 0;
        aux[-8] = ((src[-9] + src[-6] + src[-3] + src[0]) >> 2);
        do {
            out     = (s16*)(dst + (count & BYTE_MASK) * 4);
            out[12] = (current[0] - *dst);
            current += 1;
            out[13] = (current[0] - aux[-9]);
            current += 1;
            out[14] = (current[0] - aux[-8]);
            count += 1;
            current += 1;
        } while ((count & BYTE_MASK) < 4u);
        src += 20;
        base += 20;
        args[0]  = (s16)*dst;
        dst_next = (s16*)(dst + 4);
        args[1]  = (s16)aux[-9];
        dst += 28;
        args[2] = (s16)aux[-8];
        /* retail passes the count as a third word, which libgte.h's two-argument prototype lacks */
        ((void (*)(s32*, void*, s32))VectorNormalS)(args, dst_next, count);
        row += 1;
        aux[-2] = 0;
        aux[-1] = 0;
        aux[0]  = 0;
        aux[-6] = ((aux[-6] << 0x10) >> 0x16);
        aux[-5] = ((aux[-5] << 0x10) >> 0x16);
        aux[-4] = ((aux[-4] << 0x10) >> 0x16);
        aux += 28;
    } while ((row & BYTE_MASK) < 24u);
}

/* func_8019D800 */
/* Moves the 24 shards and writes their vertices. */
MATCH void Actor_ShatterSpinShards(void) {
    s16*          src;
    volatile u16* dst;
    volatile u16* work;
    s32           count;
    u16           tmp;
    u16           t0;
    u16           t1;
    u16           t2;
    u16           a;
    u16           b;

    dst   = MEM_PTR(u16, AREA_WORK);
    count = 0;
    work  = MEM_PTR(u16, 0x800E4804u);
    src   = (s16*)SELF(Actor)->script;
    for (;; work += 0x1C) {
        a                      = work[4];
        b                      = work[2];
        work[4]                = (a + 2);
        dst[0]                 = (dst[0] + b);
        t0                     = work[-1];
        tmp                    = work[3];
        t1                     = work[0];
        t2                     = work[4];
        work[-1]               = (t0 + tmp);
        *(u16*)(void*)&work[0] = (t1 + t2);
        Actor_ShatterWriteShard((ShatterShard*)dst, src);
        dst += 0x1C;
        src += 0x14;
        count += 1;
        if (((u32)(count & BYTE_MASK)) >= 0x18) {
            break;
        }
    }
}

/* func_8019D8C0 */
/* Writes one shard's four corners rotated by a random tumble at its centre. */
MATCH void Actor_ShatterWriteShard(ShatterShard* quad, s16* out) {
    MATRIX rot;
    VECTOR vtx;
    long   flag;
    s16*   dst;
    s32    index;

    dst = out;
    PushMatrix();
    dst += 1;
    setVector(&quad->rotation, (RANDOM_MASK(0xFC0)), (RANDOM_MASK(0xFC0)), (RANDOM_MASK(0xFC0)));
    RotMatrix(&quad->rotation, &rot);
    rot.t[0] = 0;
    rot.t[1] = 0;
    rot.t[2] = 0;
    SetTransMatrix(&rot);
    SetRotMatrix(&rot);
    index = 0;
    do {
        RotTrans(&quad->corners[index & BYTE_MASK], &vtx, &flag);
        index += 1;
        *dst = quad->pos.x + vtx.vx;
        dst += 1;
        *dst = quad->pos.y + vtx.vy;
        dst += 1;
        *dst = quad->pos.z + vtx.vz;
        dst += 1;
    } while (((index & BYTE_MASK)) < 4U);
    PopMatrix();
}

/* func_8019D9C0 */
/* Starts the eight dust puffs at the actor with random velocities. */
MATCH void Actor_ShatterStartDust(void) {
    Actor* work;
    s32*   dst;
    s32    count;
    s32*   dst2;

    dst        = MEM_PTR(s32, 0x800E4D44u);
    count      = 0;
    dst2       = MEM_PTR(s32, 0x800E4D5Cu);
    D_800E4D40 = 0x40;
    D_800E4D42 = 0;
loop:
    work        = SELF(Actor);
    *dst        = work->pos.x.fixed;
    *(dst2 - 5) = work->pos.y.fixed;
    /* The third coord word follows y.fixed with no named field. */
    *(dst2 - 4) = ((s32*)&work->pos.x.fixed)[2];
    count += 1;
    *(dst2 - 2) = RANDOM_MASK(0xFF) - 0x80;
    *(dst2 - 1) = RANDOM_MASK(0xFF) - 0x80;
    *dst2       = RANDOM_MASK(0x7F);
    VectorNormal((VECTOR*)(dst + 4), (VECTOR*)(dst + 4));
    *dst2 = *dst2 << 9;
    dst += 8;
    dst2 += 8;
    if (((count & BYTE_MASK)) < 8U) {
        goto loop;
    }
}

/* func_8019DAA0 */
/* Draws one dust puff as a semi-transparent screen quad. */
MATCH s32 Actor_ShatterDrawPuff(s32* puff, s16 quad_size, u8 brightness) {
    DVECTOR   screen;
    u16       size[2];
    POLY_FT4* primitive;

    primitive = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(primitive);
    PSX_SET_SEMI_TRANSPARENT(primitive);

    Camera_ProjectPoint(puff, &screen);
    size[0] = quad_size;
    size[1] = quad_size;
    Game_ProjectWorldPoint(puff, size, size);

    setXY4(primitive, (u16)screen.vx - ((s16)size[0] >> 1), (u16)screen.vy - ((s16)size[1] >> 1), ((u16)screen.vx - ((s16)size[0] >> 1)) + size[0], (u16)screen.vy - ((s16)size[1] >> 1),
           (u16)screen.vx - ((s16)size[0] >> 1), ((u16)screen.vy - ((s16)size[1] >> 1)) + size[1], ((u16)screen.vx - ((s16)size[0] >> 1)) + size[0], ((u16)screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(primitive, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(primitive, 160, STAGE_PALETTE_Y + 3);
    primitive->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setRGB0(primitive, brightness, brightness, brightness);

    {
        Coord cell_x = {puff[0]};
        Coord cell_y = {puff[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 2, sizeof(POLY_FT4));
    }
}

typedef struct ShatterDust {
    s8  brightness;
    s8  pad_01;
    s16 size;
} ShatterDust;

typedef struct ShatterPuff {
    VECTOR pos;
    VECTOR vel;
} ShatterPuff;

/* func_8019DC6C */
/* Moves and draws the eight dust puffs, growing them first and then fading them. */
MATCH void Actor_ShatterRunDust(void) {
    u8           scratch[32];
    ShatterPuff* rec;
    ShatterDust* state;
    s32          i;

    Camera_SetMatrix(scratch);
    state = MEM_PTR(ShatterDust, 0x800E4D40u);
    rec   = MEM_PTR(ShatterPuff, 0x800E4D44u);
    i     = 0;
    do {
        Actor_ShatterDrawPuff((s32*)rec, state->size, state->brightness);
        if (SELF(Actor)->timer >= 12u) {
            rec->pos.vx += rec->vel.vx * 2;
            rec->pos.vy += rec->vel.vy * 2;
            rec->pos.vz += rec->vel.vz * 2;
        } else {
            rec->pos.vx += rec->vel.vx;
            rec->pos.vy += rec->vel.vy;
            rec->pos.vz += rec->vel.vz;
        }
        rec += 1;
        i++;
    } while ((i & BYTE_MASK) < 8u);
    if (SELF(Actor)->timer >= 12u) {
        state->size += 0x80;
    } else {
        state->brightness -= 5;
    }
}

MATCH void Actor_DebrisRun(void) {
    g_ActorDebrisModeHandlers[SELF(Actor)->header.mode]();
}

MATCH void Actor_DebrisBurstRun(void) {
    g_ActorDebrisBurstStepHandlers[SELF(Actor)->header.step]();
}

/* K&R call keeps a0 undisturbed; the callee ignores its mode argument. */

MATCH void Actor_DebrisBurstStart(void) {
    s32    i;
    u8     index;
    Actor* work;

    for (i = 0; i < 10; i++) {
        index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = 1;
            g_SpawnedActors[index].type         = 0x34;
            g_SpawnedActors[index].header.step  = 2;
            g_SpawnedActors[index].unk_06       = i;
            work                                = SELF(Actor);
            g_SpawnedActors[index].pos.x.fixed  = work->pos.x.fixed;
            g_SpawnedActors[index].pos.y.fixed  = work->pos.y.fixed;
            g_SpawnedActors[index].pos.z.fixed  = work->pos.z.fixed;
        }
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 12));
    if (SELF(Actor)->param.unk_0B != 0) {
        g_AreaCameraRefreshCount = 3;
        g_AreaCameraOffsetZ      = (g_AreaCameraOffsetZ - 0x80);
        SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
        return;
    }
    Actor_Clear();
}

MATCH void Actor_DebrisBurstEnd(void) {
    g_AreaCameraOffsetZ = 0;
    Actor_Clear();
}

MATCH void Actor_DebrisPieceStart(void) {
    s32    jitter;
    s32    step_x;
    s32    step_y;
    s32    value;
    s32    cue_id;
    s32    index;
    u16    world_id;
    u8     active;
    u16    counter;
    Actor* work_a;
    Actor* work_b;
    Actor* work_c;
    Actor* work_d;
    Actor* work_e;
    Actor* work_f;
    Actor* work_g;

    world_id = g_GameAreaId;
    index    = 8;
loop_1:
    if (s_AreaSEIds[index] != world_id) {
        index -= 1;
        if (index >= 0) {
            goto loop_1; /* keep scanning while the id does not match */
        }
    }
    cue_id = 0x212;
    if (index < 0) {
        cue_id = 0x1B;
    }
    if (Area_SceneSelectRecord(cue_id) & BYTE_MASK) {
        Actor_Clear();
        return;
    }
    jitter                    = rand();
    work_a                    = SELF(Actor);
    counter                   = COORD_INT(work_a->pos.z);
    work_a->active_flags      = 0;
    work_b                    = SELF(Actor);
    COORD_FRAC(work_a->pos.z) = 0;
    COORD_INT(work_a->pos.z)  = (u16)(counter + (jitter & 0x7F));
    work_b->mirror            = 0;
    work_c                    = SELF(Actor);
    work_c->unk_2B            = (u8)(work_c->unk_2B + 1);
    SELF(Actor)->unk_48       = 0;
    step_x                    = RANDOM_MASK(0x7FFF);
    work_d                    = SELF(Actor);
    work_d->pos.x.fixed += step_x;
    step_y        = rand();
    work_e        = SELF(Actor);
    work_e->vel.z = 0xFFF80000;
    work_e->pos.y.fixed += (step_y & 0x7FFF);
    SELF(Actor)->vel.x = (s32)RANDOM_MASK(0xFFF);
    value              = RANDOM_MASK(0xFFF);
    work_f             = SELF(Actor);
    work_f->vel.y      = value;
    if (work_f->vel.x >= 2049) {
        active = 1;
    } else if (value >= 0x801) {
        work_f->mirror = 1;
        active         = 1;
    } else {
        active = 0;
    }
    Script_Select(active);
    ACTOR_CLEAR_TINT();
    SELF(Actor)->timer  = 16;
    SELF(Actor)->unk_0A = 8;
    work_g              = SELF(Actor);
    work_g->header.step = (u8)(work_g->header.step + 1);
}

MATCH void Actor_DebrisPieceFly(void) {
    u8     sceneTimer;
    u8     stepTimer;
    Actor* work;
    Actor* record;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    work->pos.z.fixed += work->vel.z;
    Script_AnimStepLoop();
    record     = SELF(Actor);
    sceneTimer = record->timer;
    if (sceneTimer != 0) {
        record->timer = (u8)(sceneTimer - 1);
        Area_SetDrawMode();
        return;
    }
    stepTimer = record->unk_0A;
    if (stepTimer != 0) {
        record->unk_0A = (u8)(stepTimer - 1);
        if (g_FrameCount & 0x1) {
            Area_SetDrawMode();
        }
    } else {
        Actor_Clear();
    }
}

MATCH void Actor_DebrisHopRun(void) {
    g_ActorDebrisHopStepHandlers[SELF(Actor)->header.step]();
}

MATCH void Actor_DebrisHopStart(void) {
    Actor* work;
    Actor* state;
    Actor* other;
    Actor* flags;

    Area_SceneSelectRecord(0x18);
    SELF(Actor)->active_flags       = 0;
    SELF(Actor)->mirror             = 0;
    work                            = SELF(Actor);
    work->unk_2B                    = (work->unk_2B + 1);
    SELF(Actor)->unk_48             = 0;
    state                           = SELF(Actor);
    state->tint.steps.delta.r       = 0;
    other                           = SELF(Actor);
    state->vel.z                    = 64;
    state->gravity                  = -8;
    other->tint.steps.delta.g       = 0;
    SELF(Actor)->tint.steps.delta.b = 0;
    Script_Select(8);
    flags              = SELF(Actor);
    flags->header.step = (flags->header.step + 1);
}

MATCH void Actor_DebrisHopFall(void) {
    s32 add;
    s16 dist;
    s16 limit;

    add                = SELF(Actor)->vel.z + SELF(Actor)->gravity;
    SELF(Actor)->vel.z = add;
    COORD_INT(SELF(Actor)->pos.z) += add;
    Script_AnimStepLoop();
    dist  = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    limit = COORD_INT(SELF(Actor)->pos.z);
    if (dist >= limit) {
        Actor_Clear();
        return;
    }
    if ((dist + 256 < limit) || (g_FrameCount & 0x1)) {
        Area_SetDrawMode();
    }
}

MATCH void Actor_DebrisRainRun(void) {
    g_ActorDebrisRainStepHandlers[SELF(Actor)->header.step]();
}

MATCH void Actor_DebrisRainStart(void) {
    SELF(Actor)->timer  = 0;
    SELF(Actor)->unk_0A = 5;
    SELF(Actor)->header.step++;
}

MATCH void Actor_DebrisRainSpawn(void) {
    Actor* work;
    u8     index;

    SELF(Actor)->timer += 1;
    work = SELF(Actor);
    if (work->timer == 4) {
        work->timer = 0;
        index       = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = 1;
            g_SpawnedActors[index].type         = ACCESSORY_COUNT;
            g_SpawnedActors[index].header.mode  = 2;
            g_SpawnedActors[index].header.step  = 2;
            work                                = SELF(Actor);
            g_SpawnedActors[index].pos.x.fixed  = work->pos.x.fixed;
            g_SpawnedActors[index].pos.y.fixed  = work->pos.y.fixed;
            g_SpawnedActors[index].pos.z.fixed  = work->pos.z.fixed;
        }
        SELF(Actor)->unk_0A -= 1;
        if (SELF(Actor)->unk_0A == 0) {
            Actor_Clear();
        }
    }
}

MATCH void Actor_DebrisRainPieceStart(void) {
    s32 value;
    u8  sel;

    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->unk_2B++;
    SELF(Actor)->unk_48 = 0;

    value = rand();
    {
        Actor* coord = SELF(Actor);
        coord->pos.x.fixed += value & HALF_MASK;
    }
    value = rand();
    {
        Actor* record   = SELF(Actor);
        record->gravity = -8;
        record->vel.z   = 0;
        record->pos.y.fixed += value & HALF_MASK;
    }
    value = RANDOM_MASK(3);

    if (value >= 0) {
        sel = value;
        if (value >= 3) {
            sel = 2;
        }
    } else {
        sel = 0;
    }

    ACTOR_CLEAR_TINT();
    Script_Select(sel + 0xB);
    SELF(Actor)->header.step++;
}

MATCH void Actor_DebrisRainPieceFall(void) {
    Actor* work;
    s32    value;

    Script_AnimStepLoop();
    work        = SELF(Actor);
    value       = work->vel.z + work->gravity;
    work->vel.z = value;
    COORD_INT(work->pos.z) += value;
    if (Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed) >= (s16)COORD_INT(work->pos.z)) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

MATCH void Actor_DebrisFallRun(void) {
    g_ActorDebrisFallStepHandlers[SELF(Actor)->header.step]();
}

MATCH void Actor_DebrisFallStart(void) {
    Actor* work;
    Actor* other;

    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->unk_2B       = (SELF(Actor)->unk_2B + 1);
    SELF(Actor)->unk_48       = 0;

    work                    = SELF(Actor);
    work->tint.bytes.rgb.r  = 0;
    other                   = SELF(Actor);
    work->vel.z             = 0;
    work->gravity           = -8;
    other->tint.bytes.rgb.g = 0;

    SELF(Actor)->tint.bytes.rgb.b = 0;
    Script_Select(9);

    SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
}

MATCH void Actor_DebrisFallDrop(void) {
    Actor* work;
    s32    add;
    s16    dist;

    add                = SELF(Actor)->vel.z + SELF(Actor)->gravity;
    SELF(Actor)->vel.z = add;
    COORD_INT(SELF(Actor)->pos.z) += add;
    Script_AnimStepLoop();
    work = SELF(Actor);
    dist = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    if (COORD_INT(work->pos.z) < dist) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

MATCH void Actor_DebrisDriftRun(void) {
    Callback handler = g_ActorDebrisDriftStepHandlers[SELF(Actor)->header.step];
    handler();
}

MATCH void Actor_DebrisDriftStart(void) {
    Actor* work;
    Actor* other;

    if ((u8)Area_SceneSelectRecord(0x46) != 0) {
        Actor_Clear();
        return;
    }

    SELF(Actor)->draw_layer   = (SELF(Actor)->draw_layer + 1);
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->unk_2B       = (SELF(Actor)->unk_2B + 1);
    SELF(Actor)->unk_48       = 1;

    work                          = SELF(Actor);
    work->tint.bytes.rgb.r        = 0;
    other                         = SELF(Actor);
    work->vel.y                   = -0x2000;
    work->vel.x                   = 0;
    work->vel.z                   = 64;
    other->tint.bytes.rgb.g       = 0;
    SELF(Actor)->tint.bytes.rgb.b = 0;
    Script_Select(0);
    SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
}

MATCH void Actor_DebrisDriftMove(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

MATCH void Actor_DebrisEnd(void) {
    Actor_Clear();
}
