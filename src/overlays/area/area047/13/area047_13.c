/* area047: one source file; the bytes show no boundary inside this image. */
#include "area047_13.h"

static void Area_ClearEffectRows(void);
static void Area_RingEffectDrawGlow(s16 scale);
static u8   Area_RingEffectStep(void);
static void Area_AllocRing(void);

/* func_801F2C04 */
MATCH static s32 Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_RingEffectStart(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->vel.x       = 60;
    actor->header.mode = actor->header.mode + 1;
}

/* func_801F2C6C */
MATCH void Area_RingEffectWait(void) {
    s32 remaining;

    remaining          = SELF(Actor)->vel.x - 1;
    SELF(Actor)->vel.x = remaining;
    if (remaining == 0) {
        SELF(Actor)->vel.x = 560;
        Area_ClearEffectRows();
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2CC8 */
MATCH static void Area_RingEffectGlow(void) {
    Actor* work;

    Area_RingEffectDrawGlow(0x80);
    Area_RingEffectStep();
    if ((g_FrameCount & 0x7) == 0) {
        Area_AllocRing();
    }
    work = SELF(Actor);
    if (--work->vel.x == 0) {
        work->vel.x = 16;
        work->header.mode++;
    }
}

/* func_801F2D44 */
MATCH static void Area_RingEffectFade(void) {
    s32 val;

    val = SELF(Actor)->vel.x;
    if (val > 0) {
        SELF(Actor)->vel.x = val - 1;
    }
    Area_RingEffectDrawGlow((SELF(Actor)->vel.x << 19) >> 16);
    if ((u8)Area_RingEffectStep() == 0) {
        Actor_Clear();
    }
}

/* func_801F2DB4 */
MATCH void Area_RingEffectDrawFan(s32* pos, s16 radius, u8 center_shade, u8 rim_shade) {
    DVECTOR  screen;
    Pos2     size;
    Vec2U16  projected;
    MATRIX   matrix;
    POLY_G3* prim;
    u16      angle;
    u16      next;
    u16      other;
    s16      screen_radius;

    Camera_SetMatrix(&matrix);
    Camera_ProjectPoint(pos, &screen);
    size.vx = radius;
    Game_ProjectWorldPoint(pos, &size, &projected);

    screen_radius = projected.x + ((g_FrameCount & 1) * 2);
    angle         = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        next  = angle + (ONE / 32);
        other = next & ANGLE_MASK;
        setXY0(prim, screen.vx, screen.vy);
        prim->x1 = (s16)(screen.vx + FIXED_MUL(screen_radius, rcos(angle)));
        prim->y1 = (s16)(screen.vy + FIXED_MUL(screen_radius, rsin(angle)));
        prim->x2 = (s16)(screen.vx + FIXED_MUL(screen_radius, rcos(other)));
        prim->y2 = (s16)(screen.vy + FIXED_MUL(screen_radius, rsin(other)));
        setRGB0(prim, center_shade, center_shade, center_shade);
        setRGB1(prim, rim_shade, rim_shade, rim_shade);
        setRGB2(prim, rim_shade, rim_shade, rim_shade);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

MATCH static void Area_DrawRingQuads(AreaRingEffect* ring) {
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    POLY_G4* prim;
    s32      ring_size;
    s32      pass_size;
    u16      pass;
    u16      angle;
    u16      next;
    u16      other;

    Camera_ProjectPoint((s32*)ring, &screen);
    pass = 0;
    do {
        ring_size = ring->size;
        if (pass == 0) {
            pass_size = ring_size + ring->size_delta;
            size.vx   = pass_size;
        } else {
            pass_size = ring_size - ring->size_delta;
            size.vx   = pass_size;
        }
        size.vy = (u16)ring->size;
        Game_ProjectWorldPoint(ring, &size, &scale);
        angle = 0;
        do {
            prim  = GFX_BeginPolyG4(1);
            next  = angle + (ONE / 32);
            other = next & ANGLE_MASK;
            setXY4(prim, screen.vx + FIXED_MUL((s16)scale.vx, rcos(angle)), screen.vy + FIXED_MUL((s16)scale.vx, rsin(angle)), screen.vx + FIXED_MUL((s16)scale.vx, rcos(other)),
                   screen.vy + FIXED_MUL((s16)scale.vx, rsin(other)), screen.vx + FIXED_MUL((s16)scale.vy, rcos(angle)), screen.vy + FIXED_MUL((s16)scale.vy, rsin(angle)),
                   screen.vx + FIXED_MUL((s16)scale.vy, rcos(other)), screen.vy + FIXED_MUL((s16)scale.vy, rsin(other)));
            setRGB0(prim, 0, 0, 0);
            setRGB1(prim, 0, 0, 0);
            setRGB2(prim, ring->shade, ring->shade, ring->shade);
            setRGB3(prim, ring->shade, ring->shade, ring->shade);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
            angle = next;
        } while ((u16)angle < ONE);
        pass++;
    } while (pass < 2);
}

/* func_801F31F4 */
MATCH static void Area_RingEffectDrawGlow(s16 scale) {
    VECTOR pos;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100) & HALF_MASK);
    setVector(&pos, g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, g_Game.members[0].pos.z.fixed + 0x800000);
    Area_RingEffectDrawFan(&pos, scale, 0x60, 0);
}

/* func_801F3298 */
MATCH static void Area_ClearEffectRows(void) {
    s32   index;
    void* cell;

    cell  = (void*)AREA_WORK;
    index = 0;
    do {
        FIELD(s8, cell, 0x14u) = 0;
        index += 1;
        cell += 0x18;
    } while ((index & BYTE_MASK) < 0x10U);
}

/* func_801F32C4 */
MATCH static void Area_AllocRing(void) {
    u8* p;
    u8  i;

    p = MEM_PTR(u8, AREA_WORK);
    for (i = 0; i < AREA_RING_COUNT; i++) {
        if (p[AREA_RING_FLAG_OFFSET] == 0) {
            p[AREA_RING_FLAG_OFFSET]     = 1;
            p[AREA_RING_FLAG_OFFSET + 1] = 0;
            return;
        }
        p += AREA_RING_STRIDE;
    }
}

/* func_801F330C */
MATCH static u8 Area_RingEffectStep(void) {
    AreaRingEffect* ring;
    s32*            pos;
    u8              alive;
    u8              timer;
    u8              shade;
    u8              i;

    alive = 0;
    ring  = MEM_PTR(AreaRingEffect, AREA_WORK);
    i     = 0;
    shade = 0x20;
    pos   = &g_Game.members[0].pos.x.fixed;
    for (; i < AREA_RING_COUNT; i++) {
        if (ring->active != 0) {
            alive = 1;
            switch (ring->stage) {
                case 0:
                    ring->size       = 0;
                    ring->size_delta = 0x10;
                    ring->shade      = shade;
                    ring->timer      = shade;
                    ring->stage += 1;
                    break;
                case 1:
                    ring->pos.x.fixed = pos[0];
                    ring->pos.y.fixed = pos[1];
                    ring->pos.z.fixed = pos[2] + TO_COORD(0x80);
                    ring->size += 8;
                    timer       = ring->timer - 1;
                    ring->timer = timer;
                    ring->shade -= 1;
                    if (timer == 0) {
                        ring->active = 0;
                    }
                    Area_DrawRingQuads(ring);
                    break;
            }
        }
        ring += 1;
    }
    return alive;
}

MATCH void func_801F3448(void) {
    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->pos.x.fixed = -0x3900;
        SELF(Actor)->pos.y.fixed = -0x3880;
        SELF(Actor)->pos.z.fixed = -0x7F0;
        SELF(Actor)->header.step += 1;
    }
    func_801F34A0();
}

/* Draws the animated ribbon around the actor. */
MATCH void func_801F34A0(void) {
    SVECTOR   position;
    SVECTOR   rotation;
    MATRIX    matrix;
    POLY_GT4* quad;
    long      depth;
    long      flag;
    s32       i;
    s32       angle;
    s32       shade;
    s32       u;
    s32       next;
    s32       last;

    PushMatrix();
    GFX_ADD_DITHERED_DRAW_MODE(4, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    rotation.vx = rotation.vy = rotation.vz = 0;
    position.vx                             = SELF(Actor)->pos.x.fixed;
    position.vy                             = SELF(Actor)->pos.y.fixed;
    position.vz                             = SELF(Actor)->pos.z.fixed;
    RotTransMatrix(&position, matrix, &flag);
    RotMatrix(&rotation, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    i = 0;
    u = 40;
    for (; i < 16; i++) {
        quad = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(quad);
        SetShadeTex(quad, 0);
        quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
        setUV4(quad, u - i * 2 - i / 2, 112, u - i / 2 - i * 2 - ((i & 1) + 2), 112, u - i * 2 - i / 2, 144, u - i / 2 - i * 2 - ((i & 1) + 2), 144);
        quad->clut = getClut(240, 483);
        shade      = g_FrameCount * 512;
        if (i == 0) {
            angle = shade & ANGLE_MASK;
        } else {
            angle = (shade + (i - 1) * 512) & ANGLE_MASK;
        }
        shade    = rcos(angle);
        quad->b0 = i == 0 ? (u32)i + 128 : (u32)(shade * (i - 1) >> 11) + 128;
        quad->r0 = quad->g0 = quad->b0 = quad->b0;
        quad->r1 = quad->g1 = quad->b1 = quad->r2 = quad->g2 = quad->b2 = (rcos(((i + g_FrameCount) * 512) & 0xE00) * i >> 11) - 128;
        next                                                            = i + 1;
        quad->r3 = quad->g3 = quad->b3 = (rcos(((next + g_FrameCount) * 512) & 0xE00) * next >> 11) - 128;

        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = i * 16;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = next * 16;
        angle                                                 = g_FrameCount * 512;
        if (i == 0) {
            angle &= ANGLE_MASK;
        } else {
            angle = (angle - (i - 1) * 512) & ANGLE_MASK;
        }
        shade                     = rsin(angle);
        g_ScratchPadVectors[0].vy = i == 0 ? (s16)i : shade * (i - 1) >> 12;
        shade                     = FIXED_MUL(rsin(((g_FrameCount - i) * 512) & 0xE00), i);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = shade;
        last                                                  = i + 1;
        g_ScratchPadVectors[3].vy                             = FIXED_MUL(rsin(((g_FrameCount - last) * 512) & 0xE00), last);
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -192;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = 0;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&quad->x0, (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3,
                      &depth, &flag);
        GFX_AddPrim(4, sizeof(POLY_GT4));
    }
    GFX_ADD_LAYER_DRAW_MODE(4, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    PopMatrix();
}

/* func_801F38F4 */
MATCH static void Area_PlaceAtStart(void) {
    SELF(Actor)->pos.x.fixed    = TO_COORD(18);
    g_AreaCamera.scroll_x.fixed = TO_COORD(18);
    SELF(Actor)->pos.y.fixed    = TO_COORD(36);
    g_AreaCamera.scroll_y.fixed = TO_COORD(36);
    Area_InitMapRenderer();
    COORD_INT(SELF(Actor)->pos.z) = 0x1220;
    Area_ScrollAdvance(4640);
    g_AreaCameraAngle.vx = -0x48A;
    D_801492DC           = 0xF8;
}

MATCH static void func_801F396C(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x3D;
}

Callback g_AreaModeHandlers[] = {
    Area_RingEffectStart,
    Area_RingEffectWait,
    Area_RingEffectGlow,
    Area_RingEffectFade,
};
