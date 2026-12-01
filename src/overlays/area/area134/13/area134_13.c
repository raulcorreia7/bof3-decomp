/* area134: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area134_13.h"
#include "Area_StepSceneModes.h"
#include <rand.h>

static void Area_QuadSpriteStart(void);
static s32  Area_QuadSpritesRun(void);
static void Area_ZubloRingDrawColumn(void);
static void Area_ZubloRingDrawSegment(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
MATCH static s32 Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_BlackShipAmmoniteEnterMode1(void) {
    Area_EnterMode1();
}

MATCH void func_801F2C78(void) {
    Actor* work;

    AREA_STEP_SCENE_MODES(work);
}

/* func_801F2D94 */
MATCH void Area_Row0AdvanceMode3(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 3;
    g_Self  = work;
}

/* func_801F2DE8 */
MATCH void Area_Row0TestCaughtMode4(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, FIELD(s32, D_801468BC, 0x0), 4);
}

/* func_801F2E68 */
MATCH void Area_Row0AdvanceMode5(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 5;
    g_Self  = work;
}

/* func_801F2EBC */
MATCH void Area_Row0TestCaughtMode6(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, FIELD(s32, D_801468BC, 0x0), 6);
}

/* func_801F2F3C */
MATCH void Area_Row0AdvanceMode7(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 7;
    g_Self  = work;
}

/* func_801F2F90 */
MATCH void Area_Row0TestCaughtMode8(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, FIELD(s32, D_801468BC, 0x0), 8);
}

/* func_801F3010 */
MATCH void Area_Row0AdvanceMode9(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 9;
    g_Self  = work;
}

/* func_801F3064 */
MATCH void Area_Row0TestCaughtMode10(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, FIELD(s32, D_801468BC, 0x0), 0xA);
}

/* func_801F30E4 */
MATCH void Area_Row0AdvanceMode11(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 0xB;
    g_Self  = work;
}

/* func_801F3138 */
MATCH void Area_Row0TestCaughtMode12(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, FIELD(s32, D_801468BC, 0x0), 0xC);
}

/* func_801F31B8 */
MATCH void Area_ChaserRestart(void) {
    Actor* work;
    u8*    flag;

    work              = SELF(Actor);
    flag              = &g_ScriptVars[1];
    work->header.mode = 0;
    if (*flag == GAME_NONE || g_ScriptVars[2] == 0x80) {
        *flag = 0;
    }
}

/* func_801F31FC */
MATCH void Area_BlackShipAmmoniteRow0StepDownToMode14(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[0]);
    actor = &g_Actors[0];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0xE;
    g_Self  = work;
    work[9] = 8;
}

/* func_801F3254 */
MATCH void Area_Row0HoldThenMode15(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0xF);
}

/* func_801F328C */
MATCH void Area_BlackShipAmmoniteRow0StepUpToMode16(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[0]);
    actor = &g_Actors[0];
    do {
        actor->pos.y.fixed += -0x4000;
        i++;
    } while ((u8)i < 4);
    work[1] = 0x10;
    g_Self  = work;
    work[9] = 8;
}

/* func_801F32E4 */
MATCH void Area_Row0HoldThenMode17(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0x11);
}

/* func_801F331C */
MATCH void Area_BlackShipAmmoniteRow0StepDownToMode18(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[0]);
    actor = &g_Actors[0];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0x12;
    g_Self  = work;
}

/* func_801F3370 */
MATCH void Area_Row0CountSteps(void) {
    Actor* work;
    u8     step;

    work              = SELF(Actor);
    step              = work->header.step;
    work->header.step = step + 1;
    if (step >= 15) {
        SELF(Actor)->header.mode = 0xD;
    } else {
        SELF(Actor)->header.mode = 0x14;
    }
}

/* func_801F33B8 */
MATCH void Area_DoNothing(void) {
}

/* FAKE: pin the scratchpad base to v0 for the mode branch. */
/* func_801F33C0 */
MATCH void Area_ChaserRetry(void) {
    FAKE_REG(Actor*, work, "v0");

    if (g_ScriptVars[1] == GAME_NONE || g_ScriptVars[2] == 0x80) {
        work              = SELF(Actor);
        work->header.mode = 0x17;
    } else {
        g_ScriptVars[1] = 0;
        ACTOR_SET_MODE(0);
    }
    SELF(Actor)->header.step = 0;
}

/* func_801F3420 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

MATCH void func_801F3440(void) {
    Actor* actor;
    u8     step;

    actor       = SELF(Actor);
    g_GameState = &g_Game.members[2];
    SELF_SET(&g_Game.members[2].header.flags);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        g_ScriptVars[1] = 0xFF;
        step            = 0x14;
    } else {
        g_ScriptVars[1] = 0xFE;
        step            = 0x1E;
    }
    g_ScriptVars[2]      = 0;
    g_ScriptVars[3]      = 0;
    g_ScenarioState.step = step;
    SELF_SET(actor);
    Actor_Clear();
}

MATCH void func_801F34DC(void) {
    u8     scene_step = 0x1E;
    Actor* work;
    s32    edge;

    work              = SELF(Actor);
    edge              = g_Actors->pos.x.fixed;
    g_Self            = g_Actors;
    g_GameState       = g_Game.members;
    work->pos.x.fixed = g_Game.members[0].pos.x.fixed - edge;
    g_Self            = work;
    do {
        *(void**)&g_Self = g_Game.members;
        g_Self           = work;
    } while (0);
    g_ScenarioState.step = scene_step;
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3560 */
MATCH static void Area_RunMode_801F3560(void) {
    SYS_DISPATCH_BYTE(D_801F57A4, SELF(Actor)->header.mode);
}

/* func_801F35A4 */
MATCH void Area_BlackShipAmmoniteRow1EnterMode1(void) {
    Area_EnterMode1();
}

/* Area_StepSceneModes_801F35D4 */
/* Area_StepSceneModes_801F35D4 */
/* func_801F35D4 */
MATCH void Area_StepSceneModes_801F35D4(void) {
    Actor* work;

    AREA_STEP_SCENE_MODES(work);
}

/* func_801F36F0 */
MATCH void Area_Row1AdvanceMode3(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 3;
    g_Self  = work;
}

/* func_801F3744 */
MATCH void Area_Row1TestCaughtMode4(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954, 4);
}

/* func_801F37C4 */
MATCH void Area_Row1AdvanceMode5(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 5;
    g_Self  = work;
}

/* func_801F3818 */
MATCH void Area_Row1TestCaughtMode6(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954, 6);
}

/* func_801F3898 */
MATCH void Area_Row1AdvanceMode7(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 7;
    g_Self  = work;
}

/* func_801F38EC */
MATCH void Area_Row1TestCaughtMode8(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954, 8);
}

/* func_801F396C */
MATCH void Area_Row1AdvanceMode9(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 9;
    g_Self  = work;
}

/* func_801F39C0 */
MATCH void Area_Row1TestCaughtMode10(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954, 0xA);
}

/* func_801F3A40 */
MATCH void Area_Row1AdvanceMode11(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 0xB;
    g_Self  = work;
}

/* func_801F3A94 */
MATCH void Area_Row1TestCaughtMode12(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954, 0xC);
}

/* func_801F3B14 */
MATCH void Area_ClearMode(void) {
    SELF(Actor)->header.mode = 0;
}

/* func_801F3B24 */
MATCH void Area_BlackShipAmmoniteRow1StepDownToMode14(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[1]);
    actor = &g_Actors[1];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0xE;
    g_Self  = work;
    work[9] = 8;
}

/* func_801F3B7C */
MATCH void Area_Row1HoldThenMode15(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0xF);
}

/* func_801F3BB4 */
MATCH void Area_BlackShipAmmoniteRow1StepUpToMode16(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[1]);
    actor = &g_Actors[1];
    do {
        actor->pos.y.fixed += -0x4000;
        i++;
    } while ((u8)i < 4);
    work[1] = 0x10;
    g_Self  = work;
    work[9] = 8;
}

/* func_801F3C0C */
MATCH void Area_Row1HoldThenMode17(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0x11);
}

/* func_801F3C44 */
MATCH void Area_BlackShipAmmoniteRow1StepDownToMode18(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[1]);
    actor = &g_Actors[1];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0x12;
    g_Self  = work;
}

/* func_801F3C98 */
MATCH void Area_Row1CountSteps(void) {
    u8 step;

    step                     = SELF(Actor)->header.step;
    SELF(Actor)->header.step = step + 1;
    if (step >= 0xF) {
        SELF(Actor)->header.mode = 0xD;
    } else {
        if (g_ScriptVars[1] == GAME_NONE || g_ScriptVars[2] == 0x80) {
            /* FAKE: pin the scratchpad base to v0 for the mode store. */
            FAKE_REG(Actor*, work, "v0");
            work              = SELF(Actor);
            work->header.mode = 0x17;
        } else {
            g_ScriptVars[1] = 0;
            ACTOR_SET_MODE(0);
        }
        SELF(Actor)->header.step = 0;
    }
}

/* func_801F3D38 */
MATCH void Area_DoNothing_801F3D38(void) {
}

/* func_801F3D40 */
MATCH void Area_DoNothing_801F3D40(void) {
}

/* func_801F3D48 */
MATCH void Area_ClearActor_801F3D48(void) {
    Actor_Clear();
}

/* func_801F3D68 */
MATCH void Area_ClearActor_801F3D68(void) {
    Actor_Clear();
}

MATCH void func_801F3D88(void) {
    Actor* work;
    void*  address;
    s32*   edge_address;
    s32    edge;

    work                 = SELF(Actor);
    address              = D_801468BC;
    edge_address         = address;
    edge                 = edge_address[0];
    g_Self               = g_Actors;
    address              = g_Game.members;
    g_GameState          = g_Game.members;
    work->pos.x.fixed    = g_Game.members[0].pos.x.fixed - edge;
    g_Self               = work;
    *(void**)&g_Self     = address;
    g_Self               = work;
    g_ScenarioState.step = 0x1E;
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3E0C */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(D_801F5804, SELF(Actor)->header.mode);
}

/* func_801F3E50 */
MATCH void Area_WaitPressRight(void) {
    if (g_PadStates[0].held == (PADLup | PADLright) || g_PadStates[0].held == (PADLright | PADLdown) || g_PadStates[0].held == PADLright) {
        SELF(Actor)->header.mode = 1;
    }
}

MATCH void func_801F3E8C(void) {
    Actor* actor;
    u8*    state;

    state = &g_ScriptVars[1];
    if (*state == 0xFE) {
        Actor_Clear();
    }
    actor          = SELF(Actor);
    g_Game.current = (PartyMember*)&D_80146110;
    SELF_SET(&D_80146110);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        *state               = 0xFF;
        g_ScriptVars[2]      = 0;
        g_ScriptVars[3]      = 0;
        g_ScenarioState.step = 0x14;
        SELF_SET(actor);
        Actor_Clear();
    } else {
        SELF_SET(actor);
        *state                   = D_801F5724[RANDOM_MASK(0xF)];
        SELF(Actor)->header.mode = 2;
    }
}

MATCH void func_801F3F78(void) {
    u8*    state;
    Actor* actor;
    u8*    p;
    u8     val;

    state = &g_ScriptVars[1];
    if (*state == 0xFE) {
        Actor_Clear();
    }
    actor          = SELF(Actor);
    g_Game.current = (PartyMember*)&D_80146110;
    SELF_SET(&D_80146110);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        *state               = 0xFF;
        g_ScriptVars[2]      = 0;
        g_ScriptVars[3]      = 0;
        g_ScenarioState.step = 0x14;
        SELF_SET(actor);
        Actor_Clear();
        return;
    }
    SELF_SET(actor);
    if (*state == 0) {
        SELF(Actor)->timer       = D_801F5724[0x10 + (RANDOM_MASK(0xF))];
        SELF(Actor)->header.mode = 3;
        return;
    }
    if (g_PadStates[0].held == (PADLup | PADLright) || g_PadStates[0].held == (PADLright | PADLdown) || g_PadStates[0].held == PADLright) {
        p   = &g_ScriptVars[2];
        val = *p;
        *p  = val + 1;
        if (val < 0x10) {
            return;
        }
        *p = 0x80;
        Actor_Clear();
    }
}

MATCH void func_801F40C8(void) {
    Actor* actor;
    u8*    state;

    state = &g_ScriptVars[1];
    if (*state == 0xFE) {
        Actor_Clear();
    }
    actor          = SELF(Actor);
    g_Game.current = (PartyMember*)&D_80146110;
    SELF_SET(&D_80146110);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        *state               = 0xFF;
        g_ScriptVars[2]      = 0;
        g_ScriptVars[3]      = 0;
        g_ScenarioState.step = 0x14;
        SELF_SET(actor);
        Actor_Clear();
    } else {
        SELF_SET(actor);
        if (SELF(Actor)->timer-- == 0) {
            g_ScenarioState.timer_06 = 0;
            SELF(Actor)->header.mode = 1;
        }
    }
}

/* func_801F41B0 */
MATCH void Area_ClearActor_801F41B0(void) {
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41D0 */
MATCH static void Area_RunMode_801F41D0(void) {
    SYS_DISPATCH_BYTE(D_801F581C, SELF(Actor)->header.mode);
}

/* func_801F4214 */
MATCH void Area_QuadEmitterInit(void) {
    s32 count;

    if (D_801F5818 == 0) {
        Area_ClearWorkColumn();
    }
    SELF(Actor)->timer   = 128;
    count                = D_801F5818 + 1;
    D_801F5818           = count;
    SELF(Actor)->work[3] = count;
    SELF(Actor)->header.mode += 1;
}

/* func_801F4288 */
MATCH void Area_QuadEmitterRun(void) {
    u8 timer;

    if (!(SELF(Actor)->timer & 0x3)) {
        Area_QuadSpriteStart();
    }
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (!(timer & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
    Area_QuadSpritesRun();
}

/* func_801F4310 */
MATCH void Area_QuadEmitterEnd(void) {
    if (!(Area_QuadSpritesRun() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4344 */
MATCH static void Area_RunMode_801F4344(void) {
    SYS_DISPATCH_BYTE(D_801F5828, SELF(Actor)->header.mode);
}

/* func_801F4388 */
MATCH void Area_ZubloRingStart(void) {
    Actor* work;
    Actor* work2;
    s32    x;
    s32    y;
    s32    z;

    Area_ClearWorkColumn();
    work                   = SELF(Actor);
    x                      = work->pos.x.fixed;
    y                      = work->pos.y.fixed;
    z                      = work->pos.z.fixed;
    work->timer            = 64;
    work2                  = SELF(Actor);
    /* FAKE: indexed stores across gravity and active_flags preserve the coordinate load order. */
    MEM_PTR(s16, work)[16] = 0;
    MEM_PTR(s32, work)[9]  = 0x1000000;
    work->vel.x            = x;
    work->vel.y            = y;
    work->vel.z            = z;
    work->vars[1]          = z;
    work2->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
}

#include "overlays/area/shared/Area_ZubloRingGrow.h"

/* func_801F44C0 */
MATCH void Area_ZubloRingFade(void) {
    if (--SELF(Actor)->timer == 0) {
        Actor_Clear();
    } else {
        /* FAKE: gravity is s32 but asm accesses offset 0x20 as u16; active_flags is u8 but asm accesses 0x24 as s32 */
        LOHU(SELF(Actor)->gravity) -= 0x200;
        FIELD(s32, g_Self, 0x24) -= 0x100000;
        Area_ZubloRingDrawColumn();
    }
}

/* func_801F453C */
MATCH void Area_ClearActor_801F453C(void) {
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F455C */
MATCH static void Area_RunMode_801F455C(void) {
    SYS_DISPATCH_BYTE(D_801F5838, SELF(Actor)->header.mode);
}

/* func_801F45A0 */
MATCH void Area_BlackShipAmmoniteSeedVelocity(void) {
    Actor* work;
    s32    sample_y;

    work        = SELF(Actor);
    work->vel.x = work->pos.x.fixed + TO_COORD(-1);
    sample_y    = work->pos.y.fixed + TO_COORD(-1);
    work->vel.y = sample_y;
    {
        Coord x = {work->vel.x};
        Coord y = {sample_y};

        work->vel.z = Area_HeightSample(x.fixed, y.fixed) << 0x10;
    }
    work->vars[1]      = 0;
    SELF(Actor)->timer = 10;
    SELF(Actor)->header.mode += 1;
}

/* func_801F4624 */
MATCH void Area_TurnSpinEffect(void) {
    Actor* work;
    Actor* work2;
    Actor* work3;
    u8     count;

    work = SELF(Actor);
    Area_ZubloRingDraw(&work->vel.x, work->vars[1]);
    work2 = SELF(Actor);
    work->vars[1] += 0x1199;
    count        = (work2->timer - 1);
    work2->timer = count;
    if (count == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 15));
        work3 = SELF(Actor);
        work3->header.mode++;
    }
}

/* func_801F46AC */
MATCH void Area_ClearActor_801F46AC(void) {
    Actor_Clear();
}

/* func_801F46CC */
MATCH void Area_ClearActor_801F46CC(void) {
    Actor_Clear();
}

/* func_801F46EC */
MATCH static void Area_QuadSpriteDraw(AreaQuadSprite* sprite) {
    DVECTOR   screen;
    u16       size[2];
    s32*      object;
    POLY_FT4* prim;
    u8        shade;

    object = &sprite->origin.x;
    prim   = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(object, &screen);
    size[0] = sprite->half_size;
    size[1] = sprite->half_size;
    Game_ProjectWorldPoint(object, size, size);

    setXY4(prim, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1), (screen.vx - ((s16)size[0] >> 1)) + size[0], screen.vy - ((s16)size[1] >> 1), screen.vx - ((s16)size[0] >> 1),
           (screen.vy - ((s16)size[1] >> 1)) + size[1], (screen.vx - ((s16)size[0] >> 1)) + size[0], (screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(prim, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    shade       = sprite->shade;
    prim->b0    = shade;
    prim->g0    = shade;
    prim->r0    = shade;

    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F48B0 */
MATCH static void Area_QuadSpriteStart(void) {
    AreaQuadSprite* record;

    record = (AreaQuadSprite*)Area_FindFreeEffectRow();
    if (record == NULL) {
        return;
    }
    record->unk_00[0] = SELF(Actor)->work[3];
    record->unk_00[1] = 0;
    record->unk_00[2] = 0;
    record->shade     = 0x80;
    record->half_size = 0x80;
    record->origin.x  = SELF(Actor)->pos.x.fixed;
    record->origin.y  = SELF(Actor)->pos.y.fixed;
    record->unk_10    = 0;
    record->unk_18    = 0x1800;
    record->unk_1C    = 0;
    record->unk_20    = 0;
}

/* func_801F4938 */
MATCH u8* Area_FindFreeEffectRow(void) {
    u8* p;
    u8  i;

    p = (u8*)AREA_QUAD_SPRITES;
    for (i = 0; i < 32; i++) {
        if (p[0] == 0) {
            return p;
        }
        p += 0x28;
    }
    return NULL;
}

#include "shared/Area_ClearWorkColumn.h"

/* Steps the quad sprites whose owner byte is the acting row: grow, fade, shrink, then free. */
/* func_801F49A0 */
MATCH static s32 Area_QuadSpritesRun(void) {
    MATRIX          matrix;
    AreaQuadSprite* work;
    u8              found;
    u8              i;

    Camera_SetMatrix(&matrix);
    found = 0;
    work  = AREA_QUAD_SPRITES;
    i     = 0;
    do {
        if (work->unk_00[0] != SELF(Actor)->work[3]) {
            goto next;
        }
        found = 1;
        switch (work->unk_00[1]) {
            case 0:
                work->half_size += 4;
                if ((work->unk_00[2] += 1) == 8) {
                    work->unk_00[1] += 1;
                }
                break;
            case 1:
                work->shade -= 8;
                if ((work->unk_00[2] += 1) == 16) {
                    work->unk_00[1] += 1;
                }
                break;
            case 2:
                work->half_size -= 16;
                if ((work->unk_00[2] += 1) == 24) {
                    work->unk_00[1] += 1;
                }
                break;
            case 3:
                work->half_size -= 16;
                if ((work->unk_00[2] += 1) == 32) {
                    work->unk_00[0] = 0;
                }
                break;
        }
        work->origin.x += work->unk_18;
        work->half_size += 8;
        work->origin.y += work->unk_1C;
        {
            Coord sample_x = {work->origin.x};
            Coord sample_y = {work->origin.y};

            work->unk_10 = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
        }
        Area_QuadSpriteDraw(work);
    next:
        work++;
        i++;
    } while ((i & BYTE_MASK) < 32);
    return found;
}

#include "overlays/area/shared/Area_DrawRingColumn.h"

/* func_801F4B6C */
MATCH static void Area_ZubloRingDrawColumn(void) {
    AREA_DRAW_RING_COLUMN(192);
}

/* func_801F4E64 */
MATCH static void Area_ZubloRingDraw(s32* center, s32 radius) {
    u8  scratch[32];
    s32 i;
    s32 index;

    Camera_SetMatrix(scratch);
    i = 0;
    do {
        index = i & BYTE_MASK;
        Area_ZubloRingDrawSegment(center, radius, (index << 10), D_801F5848[index], D_801F5858[index]);
        i += 1;
    } while (((i & BYTE_MASK)) < 4u);
}

#include "overlays/area/shared/Area_ZubloRingDrawSegment.h"

u8 D_801F5724[32] = {0x03, 0x04, 0x04, 0x05, 0x03, 0x05, 0x04, 0x04, 0x04, 0x03, 0x04, 0x04, 0x05, 0x05, 0x04, 0x05,
                     0x1E, 0x1E, 0x3C, 0x3C, 0x3C, 0x3C, 0x1E, 0x1E, 0x1E, 0x3C, 0x3C, 0x3C, 0x28, 0x28, 0x28, 0x28};

Callback g_AreaModeHandlers[24] = {Area_BlackShipAmmoniteEnterMode1,
                                   func_801F2C78,
                                   Area_Row0AdvanceMode3,
                                   Area_Row0TestCaughtMode4,
                                   Area_Row0AdvanceMode5,
                                   Area_Row0TestCaughtMode6,
                                   Area_Row0AdvanceMode7,
                                   Area_Row0TestCaughtMode8,
                                   Area_Row0AdvanceMode9,
                                   Area_Row0TestCaughtMode10,
                                   Area_Row0AdvanceMode11,
                                   Area_Row0TestCaughtMode12,
                                   Area_ChaserRestart,
                                   Area_BlackShipAmmoniteRow0StepDownToMode14,
                                   Area_Row0HoldThenMode15,
                                   Area_BlackShipAmmoniteRow0StepUpToMode16,
                                   Area_Row0HoldThenMode17,
                                   Area_BlackShipAmmoniteRow0StepDownToMode18,
                                   Area_Row0CountSteps,
                                   Area_DoNothing,
                                   Area_ChaserRetry,
                                   Area_ClearActor,
                                   func_801F3440,
                                   func_801F34DC};
Callback D_801F57A4[24]         = {Area_BlackShipAmmoniteRow1EnterMode1,
                                   Area_StepSceneModes_801F35D4,
                                   Area_Row1AdvanceMode3,
                                   Area_Row1TestCaughtMode4,
                                   Area_Row1AdvanceMode5,
                                   Area_Row1TestCaughtMode6,
                                   Area_Row1AdvanceMode7,
                                   Area_Row1TestCaughtMode8,
                                   Area_Row1AdvanceMode9,
                                   Area_Row1TestCaughtMode10,
                                   Area_Row1AdvanceMode11,
                                   Area_Row1TestCaughtMode12,
                                   Area_ClearMode,
                                   Area_BlackShipAmmoniteRow1StepDownToMode14,
                                   Area_Row1HoldThenMode15,
                                   Area_BlackShipAmmoniteRow1StepUpToMode16,
                                   Area_Row1HoldThenMode17,
                                   Area_BlackShipAmmoniteRow1StepDownToMode18,
                                   Area_Row1CountSteps,
                                   Area_DoNothing_801F3D38,
                                   Area_DoNothing_801F3D40,
                                   Area_ClearActor_801F3D48,
                                   Area_ClearActor_801F3D68,
                                   func_801F3D88};
Callback D_801F5804[5]          = {Area_WaitPressRight, func_801F3E8C, func_801F3F78, func_801F40C8, Area_ClearActor_801F41B0};

s32 D_801F5818 = 0;

Callback D_801F581C[3] = {Area_QuadEmitterInit, Area_QuadEmitterRun, Area_QuadEmitterEnd};
Callback D_801F5828[4] = {Area_ZubloRingStart, Area_ZubloRingGrow, Area_ZubloRingFade, Area_ClearActor_801F453C};
Callback D_801F5838[4] = {Area_BlackShipAmmoniteSeedVelocity, Area_TurnSpinEffect, Area_ClearActor_801F46AC, Area_ClearActor_801F46CC};

s32 D_801F5848[732] = {1,           -1,          -1,          1,           1,           1,           -1,          -1,          2883584,     638723632,   38,          2883584,
                       538060328,   36,          8855640,     746597888,   1507841,     8858200,     981478912,   1507841,     12329297,    1199585280,  1507841,     8988974,
                       780165632,   197121,      217448692,   1881998065,  16880385,    520096768,   -2013265404, 131071,      26411376,    1114113,     132135,      50331529,
                       49413633,    -1828650960, 197376,      69730351,    -16187390,   -1241644801, 755055104,   -2147483132, -16776448,   -657153,     31326625,    -66977058,
                       -435954146,  192,         269533697,   -998193904,  2031618,     16774175,    -217865984,  16713219,    215876274,   46423903,    251662080,   -16382989,
                       -570248704,  181261,      772276232,   45221554,    -51114530,   1609251840,  -1050714273, 33620225,    12914684,    570429965,   16577536,    50176,
                       -350289889,  232653490,   503382004,   16015199,    -1583211008, -569855482,  1772814,     183762979,   144769216,   266207689,   180356084,   772610209,
                       -855301371,  255,         64756,       -1293220703, -200417790,  -1575091969, 503316724,   -1297981601, 219078152,   2621467,     12585716,    29952161,
                       66326494,    112331456,   115213790,   -569836542,  219717897,   86443310,    255,         78780065,    212,         2025325824,  -1576684843, 255,
                       255,         -2145429248, -2145429236, -2145429088, -2145429020, -2145429000, 33620099,    84149123,    -2139093245, 526086,      185207171,   235736195,
                       286265219,   336794243,   387323267,   437852291,   27281736,    14550706,    44040675,    15663777,    15681864,    15681864,    -1570831138, 15688609,
                       15688609,    15688609,    620764941,   128010245,   1600085855,  6926,        570465364,   144810655,   13070,       462418,      722358528,   240254976,
                       1358954503,  13070,       462418,      722358528,   240254976,   1358954503,  -1828019806, -1566628352, -1583216925, -1576541427, 15688609,    621092877,
                       178341893,   1671497694,  239,         621093389,   178341893,   1671497950,  239,         -1624899439, -1610030119, -284843775,  15664545,    15664545,
                       -1624899431, -1591208800, 61189,       346098398,   -284843736,  346098654,   94478888,    239,         15688609,    15688609,    15688609,    621093389,
                       178341893,   -1624899437, -1576606814, 132320673,   -278683230,  621092877,   178341893,   1671497694,  239,         620764941,   178341893,   1671497950,
                       239,         16781070,    118418986,   1671495680,  239,         16781070,    118418986,   1671495680,  239,         16781070,    118418986,   1671495680,
                       239,         687877133,   66725893,    234882052,   -50331593,   142607092,   3935982,     193537,      62494,       -1583155938, 61283,       687877133,
                       27338757,    67372026,    3608064,     49609984,    250480768,   -201260996,  -199360510,  -182583296,  -278683230,  687877133,   44115973,    67372026,
                       3608064,     49609984,    250480768,   -201260996,  -1608646654, 62474,       1671558430,  239,         -2145428976, -2145428972, -2145428968, -2145428960,
                       -2145428956, -2145428952, -2145428948, -2145428944, -2145428940, -2145428936, -2145428920, -2145428916, -2145428912, -2145428904, -2145428900, -2145428896,
                       -2145428812, -2145428796, -2145428780, -2145428768, -2145428764, -2145428760, -2145428748, -2145428740, -2145428728, -2145428724, -2145428720, -2145428716,
                       -2145428692, -2145428676, -2145428660, -2145428644, -2145428628, -2145428612, -2145428572, -2145428532, 133366177,   -1577058300, 1378291,     111256064,
                       68551667,    16905168,    195153924,   69862387,    -217275952,  -805035001,  61346,       66257313,    -271580152,  687877389,   1600094981,  -1576344737,
                       17630451,    1476653952,  -207454207,  -2147416317, 61346,       61226,       990713249,   -2097140736, 219652514,   2883641,     1600103043,  822938083,
                       -2097142528, 61346,       -2145428344, -2145428300, -2145428292, -2145428260, -2145428256, -5242875,    -3145696,    -2031696,    -4128816,    -3145664,
                       -4128832,    65488,       -268435456,  1470589095,  1352691616,  5242885,     -3145696,    4194368,     5308368,     -3080224,    -4194240,    65488,
                       -268435456,  1872783527,  1352685479,  5242885,     32,          4194368,     5242880,     -3145696,    4194368,     202112976,   2697,        2004907911,
                       1887465607,  -5242875,    32,          2162608,     -4128816,    64,          4259776,     -201982000,  2697,        1887926151,  1887467392,  5242885,
                       65504,       -2097072,    4259792,     65472,       -4194240,    202112976,   62839,       1887926151,  1887467392,  -5242875,    65504,       -4128832,
                       -5242880,    -3080224,    -4128832,    -201982000,  62839,       2005366656,  1887924352,  -5242875,    -3080224,    2162608,     -5177392,    65504,
                       2162608,     -268435456,  0,           1887989915,  2005432219,  5242885,     -3080224,    -2097072,    5242880,     -3145696,    2097232,     268435456,
                       0,           2006675611,  2005430408,  -4194299,    64,          4259776,     4259792,     64,          4194368,     65488,       4096,        1885894504,
                       1887401855,  -4194299,    65472,       -4194240,    -4194304,    -3080256,    -4194240,    65488,       61440,       2004842344,  1887400040,  -4194299,
                       -3145664,    2162624,     4259664,     -3145664,    2097216,     65360,       -62910578,   1349020520,  1350527871,  4194309,     -11468864,   -4194240,
                       4259792,     -11534304,   4194368,     268500944,   0,           1805078679,  1803571334,  -4194299,    -11468864,   2162624,     -4128944,    -3080256,
                       4259776,     -268369968,  0,           1350979735,  1803578263,  4194309,     -3080256,    -4194240,    -4128944,    -3080256,    -4128832,    65360,
                       61440,       2020119400,  2021626751,  4194309,     -17825664,   4194368,     5308144,     -17825664,   4194384,     65264,       -268435456,  2017951559,
                       2017427263,  -4194299,    -17825664,   8454064,     -4129040,    -17825728,   4259760,     65264,       -268435456,  2135392063,  2017949759,  2097157,
                       -15728512,   4194336,     4259600,     -17825664,   4194368,     -205127952,  -173080576,  2018606929,  2018017096,  -2097147,    -15728512,   8454080,
                       -2031888,    -15728576,   4259776,     205258480,   -173080576,  2134802229,  2017359925,  7340037,     -15728512,   8388640,     5308176,     -17825664,
                       8388672,     65264,       4096,        -2041739718, -2142797760, -7340027,    -15728512,   8454064,     -2031888,    -15728512,   8454080,     65264,
                       4096,        -2142796211, -2143254982, 7340037,     -15728576,   8388720,     5308176,     -17825728,   8388688,     205258480,   -173080576,  2134210613,
                       2134800446,  -7340027,    -15728576,   4259760,     -7274768,    -15728512,   8454064,     -205127952,  -173080576,  2018015313,  2135457617,  5242885,
                       -13631360,   8388720,     5308176,     -13631424,   4194416,     205258512,   173080576,   2136637266,  2019194962,  -5242875,    -13631360,   4259760,
                       -7274704,    -15728512,   4259728,     -205127920,  173080576,   2016706356,  2016182060,  4194309,     -13631360,   4194368,     2162480,     -15728512,
                       4194336,     -205127920,  173080576,   2016706356,  2016182060,  -4194299,    -13631360,   8454112,     -4129008,    -13631424,   4259808,     205258512,
                       173080576,   2136637266,  2019194962,  2097157,     -15728512,   8388720,     4259600,     -13631360,   8388688,     65328,       4096,        -2026207411,
                       -1925149369, -2097147,    -15728512,   8454080,     -7274704,    -15728512,   8454064,     65328,       4096,        -1925150918, -1924692147, -2097147,
                       -20971456,   -6225952,    2162368,     -20971456,   -6291424,    65216,       -268435456,  1343254288,  1343909658,  -2097147,    -11468896,   -6291424,
                       -2031792,    -20906080,   -6291424,    65216,       61440,       1935176545,  1616404577,  -7340027,    -20971456,   -2031728,    -2031936,    -20971456,
                       -6225952,    65216,       -268435456,  1593863936,  1343188751,  7340037,     -20971456,   4194336,     7405248,     -20906016,   -6291424,    65216,
                       -268435456,  1864068906,  1343971114,  2097157,     -11534272,   4259808,     2162512,     -20971456,   4259808,     65216,       4096,        -2096069862,
                       1880125466,  7340037,     -11468832,   -2097040,    2162368,     -11468896,   -6291424,    162725568,   62278,       1614836544,  1616343895,  -7340027,
                       -11468832,   -6225952,    -7274672,    -20906016,   -6225952,    -162595136,  62278,       1935110976,  1616339008,  7340037,     -11534272,   4194416,
                       7405248,     -11468832,   -2097040,    268500672,   0,           1613787952,  1614771007,  -7340027,    -11534272,   -2031728,    -7274672,    -20971456,
                       -2031728,    -268370240,  0,           1933538096,  1614766128,  2097157,     -11534272,   4194336,     7405248,     -11534272,   4194416,     65216,
                       4096,        1880785690,  1881834282,  -2097147,    -11534272,   4259728,     -2031792,    -20971456,   4259728,     65216,       4096,        -2097118448,
                       1879076880,  -2147483609, -2145428204, -2145431276, -2145431148, -2145431108, -2145431068, -2145431040, -2145430912, -2145430872, -2145430832, -2145430704,
                       -2145430576, -2145430548, -2145430420, -2145430292, -2145430148, -2145430004, -2145429864, -2145429328, 0,           -2145426644, 0,           -2145428996,
                       -2145428488, -2145428452, -2145428224, -2145429376, 0,           0,           0,           3,           0,           0,           -2145426636, 0};
