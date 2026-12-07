/* area119: one source file; the bytes show no boundary inside this image. */
#include "area119_13.h"

static void Area_HugeSlugDrawRays(s32 level);

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(119);

static void Area_HugeSlugDrawSlide(void);
static void Area_HugeSlugDrawColumn(s32 steps);

/* func_801F2C04 */
MATCH static void Area_HugeSlugShakeUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F45C4 + 0x8, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH static void Area_PickRandomMode(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = D_801F45C4[RANDOM_MASK(7)];
}

/* func_801F2C88 */
MATCH static void Area_HugeSlugShakeNudgeY(void) {
    u8* actor;
    u8* work;
    s32 i;

    i      = 0;
    work   = SELF(u8);
    g_Self = D_80146920;
    actor  = D_80146920;
    do {
        FIELD(s32, actor, 0x38u) += 0x400;
        i++;
    } while ((u8)i < 4);
    work[1] = 2;
    g_Self  = work;
    work[9] = 4;
}

/* func_801F2CE0 */
MATCH static void Area_HugeSlugShakeHoldY(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer + 0xFF;
    if (timer == 0) {
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F2D18 */
MATCH static void Area_HugeSlugShakeBackY(void) {
    u8* actor;
    u8* work;
    s32 i;

    i      = 0;
    work   = SELF(u8);
    g_Self = D_80146920;
    actor  = D_80146920;
    do {
        FIELD(s32, actor, 0x38u) -= 0x400;
        i++;
    } while ((u8)i < 4);
    work[1] = 7;
    g_Self  = work;
    work[9] = 0;
}

/* func_801F2D6C */
MATCH static void Area_HugeSlugShakeNudgeX(void) {
    u8* actor;
    u8* work;
    s32 i;

    i      = 0;
    work   = SELF(u8);
    g_Self = D_80146920;
    actor  = D_80146920;
    do {
        FIELD(s32, actor, 0x34u) += 0x400;
        i++;
    } while ((u8)i < 4);
    work[1] = 5;
    g_Self  = work;
    work[9] = 4;
}

/* func_801F2DC4 */
MATCH static void Area_HugeSlugShakeHoldX(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer + 0xFF;
    if (timer == 0) {
        SELF(Actor)->header.mode = 6;
    }
}

/* func_801F2DFC */
MATCH static void Area_HugeSlugShakeBackX(void) {
    u8* actor;
    u8* work;
    s32 i;

    i      = 0;
    work   = SELF(u8);
    g_Self = D_80146920;
    actor  = D_80146920;
    do {
        FIELD(s32, actor, 0x34u) -= 0x400;
        i++;
    } while ((u8)i < 4);
    work[1] = 7;
    g_Self  = work;
    work[9] = 0;
}

/* func_801F2E50 */
MATCH static void Area_HugeSlugShakeRepeat(void) {
    if (g_ScriptVars[0] == 0x28) {
        Actor_Clear();
    } else {
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F2E98 */
MATCH static void Area_HugeSlugSlideUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F45C4 + 0x28, SELF(Actor)->header.step);
}

/* Clears the work halfword, routes the state by the overlay flag and the camera,
 * then draws. */
/* func_801F2EDC */
MATCH static void Area_HugeSlugSlideStart(void) {
    /* The map bundle's fixed address; its width is the cell row stride. */
    u8* bundle;
    s32 dx;
    s16 screen_y_offset;

    SELF(Actor)->screen_y = 0;
    if (SYS_TestFlag(D_80144ED0, 0x0F) == 0) {
        bundle                                 = MEM_PTR(u8, MAP_BUNDLE_BASE);
        g_AreaCellCodes[bundle[0] * 62 + 0x41] = 0x52;
        g_AreaCellCodes[bundle[0] * 63 + 0x41] = 0x52;
        SELF(Actor)->header.step               = 5;
    } else {
        SELF(Actor)->header.step += 1;
        dx = g_Game.members[0].pos.x.fixed - 0x428000;
        if (ABS(dx) <= 0x8000 && (Area_DistanceTo(g_Game.members[0].pos.y.fixed, -0x3E0000) <= 0x10000 || Area_DistanceTo(g_Game.members[0].pos.y.fixed, -0x3F0000) <= 0x10000)) {
            screen_y_offset          = -0x100;
            SELF(Actor)->screen_y    = screen_y_offset;
            SELF(Actor)->header.step = 3;
        }
    }
    Area_HugeSlugDrawSlide();
}

/* func_801F301C */
MATCH static void Area_HugeSlugSlideWait(void) {
    if (g_AreaSceneMode != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step = 2;
    }

    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(0x42)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x3E)) <= TO_COORD(1) || abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x3F)) <= TO_COORD(1)) {
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }

    Area_HugeSlugDrawSlide();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideUpStep.inc.c"

/* func_801F3114 */
MATCH static void Area_HugeSlugSlideOut(void) {
    AREA_SCREEN_SLIDE_UP_STEP(Area_HugeSlugDrawSlide);
}

/* func_801F3170 */
MATCH static void Area_HugeSlugSlideHold(void) {
    if (g_AreaSceneMode != 0) {
        return;
    }
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(66) + COORD_HALF)) > (TO_COORD(1) + COORD_HALF)) {
        SELF(Actor)->header.step = 4;
        return;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(62)) <= (TO_COORD(1) + COORD_HALF)) {
        return;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(63)) <= (TO_COORD(1) + COORD_HALF)) {
        return;
    }
    SELF(Actor)->header.step = 4;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideDownStep.inc.c"

/* func_801F3210 */
MATCH static void Area_HugeSlugSlideIn(void) {
    AREA_SCREEN_SLIDE_DOWN_STEP(Area_HugeSlugSlideWait, Area_HugeSlugDrawSlide);
}

/* func_801F3298 */
MATCH static void Area_HugeSlugSlideWaitFlag(void) {
    if (SYS_TestFlag(g_SceneFlagRows[9], 15) != 0) {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 0x3E + 0x41] = 0xA1;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 0x3F + 0x41] = 0xA1;
        SELF(Actor)->header.step                              = 1;
    }
    Area_HugeSlugDrawSlide();
}

/* func_801F3324 */
MATCH static void Area_HugeSlugDrawSlide(void) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;

    if ((g_AreaDrawFlags & 0x4) == 0) {
        return;
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = -0x1F40;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = SELF(Actor)->screen_y - 0x2040;
    g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = SELF(Actor)->screen_y - 0x2140;
    x                                                     = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                                                     = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz                             = -Area_HeightSample(x, y) / 2 + 0x40;
    g_ScratchPadVectors[2].vz                             = -Area_HeightSample(x, y) / 2 + 0x180;
    x1                                                    = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                                                    = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x40;
    g_ScratchPadVectors[3].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x180;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    Area_ApplyTileToQuad((0x2550 << 16) | 0x127, prim, 1);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
}

/* func_801F358C */
MATCH static void Area_HugeSlugRaysUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F45C4 + 0x40, SELF(Actor)->header.step);
}

/* func_801F35D0 */
MATCH static void Area_HugeSlugRaysWait(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3608 */
MATCH static void Area_HugeSlugRaysStep(void) {
    u8  frame = SELF(Actor)->timer;
    s32 level = 0x80;

    if (frame < 0x20) {
        level = frame * 4;
    }
    if (frame >= 0x59) {
        level = 0x80 - (frame - 0x58) * 4;
    }
    if (frame >= 0x78) {
        Actor_Clear();
    }
    Area_HugeSlugDrawRays(level);
    SELF(Actor)->timer++;
}

/* func_801F369C */
MATCH static void Area_HugeSlugDrawRays(s32 level) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       i;
    s32       j;
    s32       phase;
    s32       row;
    s32       z;
    s32       size;
    s32       tilt;
    s32       x_lo;
    s32       x_hi;
    s32       y_lo;
    s32       y_hi;
    s32       band_y;
    s32       center_x;
    s32       half;
    s32       top_z;
    s32       glow_z;
    s32       inner;

    inner = 0x18;
    /* three bands of eight quads: the pillar steps down a band and back a row at a time */
    for (i = 0; i < 3; i++) {
        center_x = -0x1F40;
        top_z    = -0x190;
        glow_z   = -0x1C0;
        band_y   = i * 0x60 - 0x2120;
        phase    = g_FrameCount & 7;
        for (j = 0; j < 8; j++) {
            z    = top_z - phase * 8 - j * 0x40;
            row  = phase + j * 8;
            prim = (POLY_FT4*)g_GfxPrimCursor;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            SetSemiTrans(prim, 1);

            /* the row's quad widens as the phase advances and leans with the band */
            size = phase * 2 + (j * 16 + inner);
            tilt = rsin(row * 16) >> 5;
            x_lo = center_x - size + tilt;
            x_hi = center_x + size + tilt;
            y_lo = band_y - size + tilt * (i - 1);
            y_hi = band_y + size + tilt * (i - 1);
            setVector(&g_ScratchPadVectors[0], x_lo, y_lo, z);
            setVector(&g_ScratchPadVectors[1], x_hi, y_lo, z);
            setVector(&g_ScratchPadVectors[2], x_lo, y_hi, z);
            setVector(&g_ScratchPadVectors[3], x_hi, y_hi, z);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
                          &depth, &flag);

            setUV4(prim, 0xE0, 0x30, 0xFF, 0x30, 0xE0, 0x4F, 0xFF, 0x4F);
            prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
            prim->clut  = getClut(160, 483);
            /* the band fades from its bottom row toward the top of the pillar */
            setRGB0(prim, (0x3F - row) * (level << 1) / 0x80, (0x3F - row) * level / 0x80, (0x3F - row) * (level << 1) / 0x80);
            GFX_AddPrim(4, sizeof(POLY_FT4));
        }

        /* the band's own sprite, projected from one point behind the pillar */
        /* FAKE: the barrier and empty block keep the x load before the projection arguments. */
        FAKE_BARRIER();
        FAKE_ORDER_FENCE();
        setVector(&g_ScratchPadVectors[0], center_x, band_y, glow_z);
        RotTransPers(g_ScratchPadVectors, (long*)g_ScratchPad.unk_34, &depth, &flag);

        half = abs(3 - ((g_FrameCount / 3 + i) & 7)) + 0x10;
        prim = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        setXY4(prim, (u16)g_ScratchPad.unk_34[0] - half, (u16)g_ScratchPad.unk_34[1] - half, (u16)g_ScratchPad.unk_34[0] + half, (u16)g_ScratchPad.unk_34[1] - half, (u16)g_ScratchPad.unk_34[0] - half,
               (u16)g_ScratchPad.unk_34[1] + half, (u16)g_ScratchPad.unk_34[0] + half, (u16)g_ScratchPad.unk_34[1] + half);
        SetSemiTrans(prim, 1);
        setUV4(prim, 0xE0, 0x30, 0xFF, 0x30, 0xE0, 0x4F, 0xFF, 0x4F);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
        prim->clut  = getClut(160, 483);
        setRGB0(prim, level * 0x60 / 0x80, level * 0x30 / 0x80, level * 0x60 / 0x80);
        {
            Coord cell_x = {TO_COORD(0x3F)};
            Coord cell_y = {TO_COORD(0x3D)};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 1, sizeof(POLY_FT4));
        }
    }
}

/* func_801F3AFC */
MATCH static void Area_HugeSlugSpawnUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F45C4 + 0x48, SELF(Actor)->header.step);
}

/* func_801F3B40 */
MATCH static void Area_HugeSlugSpawnStart(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->timer       = 1;
        SELF(Actor)->param.value = 0;
        SELF(Actor)->header.step++;
    }
}

/* func_801F3B98 */
MATCH static void Area_HugeSlugSpawnStep(void) {
    u8 index;

    if (g_AreaSceneMode == 0) {
        Actor_Clear();
        return;
    }
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        return;
    }
    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x18;
        g_SpawnedActors[index].header.mode  = 0x58;
        g_SpawnedActors[index].header.step  = 0;
        g_SpawnedActors[index].pos.x.fixed  = D_801F4614[SELF(Actor)->param.value].x << 12;
        g_SpawnedActors[index].pos.y.fixed  = D_801F4614[SELF(Actor)->param.value].y << 12;
        SELF(Actor)->timer                  = RANDOM_MASK(15) + 20;
        SELF(Actor)->param.value            = (SELF(Actor)->param.value + 1) & 0x7;
    }
}

/* func_801F3D08 */
MATCH static void Area_HugeSlugColumnUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F45C4 + 0x70, SELF(Actor)->header.step);
}

/* func_801F3D4C */
MATCH static void Area_HugeSlugColumnStart(void) {
    SELF(Actor)->timer = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    SELF(Actor)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TimedDrawStep.inc.c"

/* Area_DrawTimedStep */
/* Area_DrawTimedStep */
/* func_801F3D90 */
MATCH static void Area_DrawTimedStep(void) {
    AREA_TIMED_DRAW_STEP(Area_HugeSlugDrawColumn);
}

/* func_801F3E18 */
MATCH static void Area_HugeSlugColumnHold(void) {
    Area_HugeSlugDrawColumn(7);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 31U) {
        SELF(Actor)->timer = 31;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3E94 */
MATCH static void Area_HugeSlugColumnFade(void) {
    Area_HugeSlugDrawColumn(SELF(Actor)->timer >> 2);
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer < 8) {
        Actor_Clear();
    }
}

/* func_801F3F04 */
MATCH static void Area_HugeSlugDrawColumn(s32 steps) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       i;
    s32       phase;
    s32       step;
    s32       spread;
    s32       shade;
    s32       band;
    s32       x;
    s32       y;
    s32       top;

    phase = (g_FrameCount * 4) & 7;
    step  = phase * steps;
    x     = (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    y     = (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    top   = -0x80;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        setVector(&g_ScratchPadVectors[0], x, y, top - step - i * steps * 8);
        RotTransPers(g_ScratchPadVectors, (long*)g_ScratchPad.unk_34, &depth, &flag);
        spread   = step / 16 + 4 + ((i < 4) ? i * steps / 2 : steps * 2);
        band     = ((7 - i) * 8 + (7 - phase)) << 17;
        shade    = 8 - steps;
        shade    = band / shade;
        prim->x0 = prim->x2 = (u16)g_ScratchPad.unk_34[0] - spread;
        prim->x1 = prim->x3 = (u16)g_ScratchPad.unk_34[0] + spread;
        prim->y0 = prim->y1 = (u16)g_ScratchPad.unk_34[1] - spread;
        prim->y2 = prim->y3 = (u16)g_ScratchPad.unk_34[1] + spread;
        Area_ApplyTileToQuad((shade & 0xF80000) | (0xBAu << 24) | 0x9124u, prim, 1);
        prim->g0 >>= 1;
        i++;
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
    } while (i < 8);
}

/* Area_ClaimPartySlot0Type1 */
/* Area_ClaimPartySlot0Type1 */
/* func_801F4138 */
MATCH static void Area_ClaimPartySlot0Type1(void) {
    Area_ClaimPartyActor(0, (D_801F45C4 + 0x80u), 1);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F4224 */
MATCH static void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, (D_801F45C4 + 0x80u), 4);
}

/* Area_ClaimPartySlot0Type1_801F42A4 */
/* Area_ClaimPartySlot0Type1_801F42A4 */
/* func_801F42A4 */
MATCH static void Area_ClaimPartySlot0Type1_801F42A4(void) {
    Area_ClaimPartyActor(0, (D_801F45C4 + 0x8Cu), 1);
}

/* Area_ClaimPartySlot1Type1 */
/* Area_ClaimPartySlot1Type1 */
/* func_801F4324 */
MATCH static void Area_ClaimPartySlot1Type1(void) {
    Area_ClaimPartyActor(1, (D_801F45C4 + 0x8Cu), 1);
}

/* Area_ClaimPartySlot2Type1 */
/* Area_ClaimPartySlot2Type1 */
/* func_801F43A4 */
MATCH static void Area_ClaimPartySlot2Type1(void) {
    Area_ClaimPartyActor(2, (D_801F45C4 + 0x8Cu), 1);
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F4424 */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, (D_801F45C4 + 0x8Cu), 3);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F44A4 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, (D_801F45C4 + 0x80u), 4);
}

/* func_801F4524 */
MATCH static void Area_HugeSlugSetSceneFlag60(void) {
    SYS_SetFlag(g_SceneFlags, 60);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}

/* func_801F4554 */
MATCH static void Area_HugeSlugClearSceneFlag60(void) {
    SYS_ClearFlag(g_SceneFlags, 60);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}

/* func_801F4584 */
MATCH static void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 0xA;
            break;
        case 1:
            g_ScriptVars[0] = 0x14;
            break;
    }
}
