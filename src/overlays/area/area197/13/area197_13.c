/* area197: one source file; the bytes show no boundary inside this image. */
#include "area197_13.h"

static void Area_ChimeraInitDots(u16 start, u16 end, Vec3S32* from, Vec3S32* to);

static void Area_ChimeraClearChips(void);
static void Area_ChimeraClearDots(void);
static void Area_ChimeraInitChips(u16 start, u16 end, Vec3S32* from, Vec3S32* to);
static s32  Area_ChimeraMoveChips(void);
static s32  Area_ChimeraMoveDots(void);
static void Area_ChimeraDrawFloor(s32 shade, s32 rise);

/* func_801F2C04 */
MATCH static void Area_ChimeraShardsUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaChimeraShardsModeHandlers, SELF(Actor)->header.mode);
}

MATCH void func_801F2C48(void) {
    Vec3S32 from;
    Vec3S32 to;

    Area_ChimeraClearChips();
    Area_ChimeraClearDots();

    from.x = TO_COORD(2);
    from.y = TO_COORD(119);
    from.z = TO_COORD(-256);
    to.x   = TO_COORD(5);
    to.y   = TO_COORD(119);
    to.z   = TO_COORD(512);
    Area_ChimeraInitChips(0, 32, &from, &to);
    Area_ChimeraInitDots(0, 32, &from, &to);

    from.x = TO_COORD(5);
    from.y = TO_COORD(119);
    from.z = TO_COORD(-256);
    to.x   = TO_COORD(10);
    to.y   = TO_COORD(119);
    to.z   = TO_COORD(512);
    Area_ChimeraInitChips(32, 96, &from, &to);
    Area_ChimeraInitDots(32, 96, &from, &to);

    from.x = TO_COORD(10);
    from.y = TO_COORD(119);
    from.z = TO_COORD(-256);
    to.x   = TO_COORD(13);
    to.y   = TO_COORD(119);
    to.z   = TO_COORD(512);
    Area_ChimeraInitChips(96, 128, &from, &to);
    Area_ChimeraInitDots(96, 128, &from, &to);

    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
    SELF(Actor)->header.step = 0;
    SELF(Actor)->header.mode++;
}

/* func_801F2DA4 */
MATCH static void Area_ChimeraShardsFall(void) {
    MATRIX matrix;
    u8     first;
    u8     second;

    if (SELF(Actor)->header.step == 0) {
        g_AreaSceneMode = 1;
        Area_CellSetPalette(2, 119);
        SELF(Actor)->header.step++;
    }
    Camera_SetMatrix(&matrix);
    first  = Area_ChimeraMoveChips();
    second = Area_ChimeraMoveDots();
    if (first != 0 || second != 0) {
        return;
    }
    SELF(Actor)->header.mode++;
}

/* func_801F2E54 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2E74 */
MATCH static void Area_ChimeraDrawChip(SparkParticle* spark) {
    POLY_F3* poly;
    /* FAKE: retail reserves 16 more frame bytes than the two cell positions take; no statement uses them. */
    FAKE_STACK_PADS(u8, 16);

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0,
                GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK, NULL);
    {
        Coord cell_x = {spark->pos.vx};
        Coord cell_y = {spark->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, -2, sizeof(DR_MODE));
    }
    poly = GFX_CURSOR(POLY_F3);
    SetPolyF3(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    Camera_ProjectPoint(&spark->pos.vx, POLY_XY(poly, 0));
    poly->x1 = poly->x0 + D_801F4328[spark->frame].dx1;
    poly->y1 = poly->y0 + D_801F4328[spark->frame].dy1;
    poly->x2 = poly->x0 + D_801F4328[spark->frame].dx2;
    poly->y2 = poly->y0 + D_801F4328[spark->frame].dy2;
    setRGB0(poly, 0, spark->header.shade, spark->header.shade);
    {
        Coord cell_x = {spark->pos.vx};
        Coord cell_y = {spark->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, -2, sizeof(POLY_F3));
    }
}

/* func_801F2FC4 */
MATCH static s32 Area_ChimeraMoveChips(void) {
    SparkParticle* spark;
    s32            alive;
    u16            i;
    u8             life;

    alive = 0;
    spark = AREA_WORK_AS(SparkParticle);
    i     = 0;
    do {
        if (spark->header.active != 0) {
            spark->pos.vx += spark->velocity.vx;
            spark->pos.vy += spark->velocity.vy;
            spark->pos.vz += spark->velocity.vz;
            spark->velocity.vz -= TO_COORD(4);
            if (spark->pos.vz < -TO_COORD(512)) {
                spark->pos.vz      = -TO_COORD(512);
                spark->velocity.vz = -spark->velocity.vz;
            }
            spark->header.shade -= 2;
            spark->frame       = RANDOM_MASK(7);
            life               = spark->header.life - 1;
            spark->header.life = life;
            if (life == 0) {
                spark->header.active = 0;
            }
            Area_ChimeraDrawChip(spark);
            alive = 1;
        }
        spark++;
        i++;
    } while (i < 128);
    return alive;
}

/* func_801F30E4 */
MATCH static void Area_ChimeraClearChips(void) {
    s32 i;
    s8* p;

    p = AREA_WORK_AS(s8);
    i = 0;
    do {
        *p = 0;
        i += 1;
        p += 0x28;
    } while ((i & HALF_MASK) < 0x80U);
}

/* func_801F3110 */
MATCH static void Area_ChimeraInitChips(u16 start, u16 end, Vec3S32* from, Vec3S32* to) {
    SparkParticle* particle;
    u16            slot;

    particle = &AREA_WORK_AS(SparkParticle)[start];
    for (slot = start; slot < end; slot++) {
        particle->pos.vx = ((RANDOM_MASK(0xFFF) << 8) % (to->x - from->x)) + from->x;
        particle->pos.vz = ((RANDOM_MASK(0xFFF) << 16) % (to->z - from->z)) + from->z;
        particle->pos.vy = from->y;
        setVector(&particle->velocity, 0, RANDOM_MASK(0xFFF) * 4 + AREA_SPARK_SPEED, 0);
        particle->header.active = 1;
        particle->header.type   = 0;
        particle->header.life   = RANDOM_MASK(0x7) + AREA_SPARK_LIFE_BASE;
        particle->header.shade  = AREA_SPARK_SHADE;
        particle->frame         = RANDOM_MASK(0x7);
        particle++;
    }
}

/* func_801F32A4 */
MATCH static void Area_ChimeraDrawDot(Actor* actor) {
    TILE_1* tile;
    /* FAKE: retail reserves 16 more frame bytes than the two cell positions take; no statement uses them. */
    FAKE_STACK_PADS(u8, 16);

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
    {
        Coord cell_x = {actor->vel.z};
        Coord cell_y = {actor->args[0]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, -2, sizeof(DR_MODE));
    }

    tile = GFX_CURSOR(TILE_1);
    SetTile1(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    Camera_ProjectPoint(&actor->vel.z, (DVECTOR*)&tile->x0);
    setRGB0(tile, 0, actor->vars[0], actor->vars[0]);
    {
        Coord cell_x = {actor->vel.z};
        Coord cell_y = {actor->args[0]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, -2, sizeof(TILE_1));
    }
}

/* func_801F3368 */
MATCH static s32 Area_ChimeraMoveDots(void) {
    AreaDropParticle* drop;
    s32               alive;
    u16               i;
    u8                life;

    alive = 0;
    drop  = AREA_DROP_ROWS;
    i     = 0;
    do {
        if (drop->header.active != 0) {
            drop->pos.vx += drop->velocity.vx;
            drop->pos.vy += drop->velocity.vy;
            drop->pos.vz += drop->velocity.vz;
            drop->velocity.vz -= TO_COORD(4);
            if (drop->pos.vz < -TO_COORD(512)) {
                drop->pos.vz      = -TO_COORD(512);
                drop->velocity.vz = -drop->velocity.vz;
            }
            drop->header.shade -= 2;
            life              = drop->header.life - 1;
            drop->header.life = life;
            if (life == 0) {
                drop->header.active = 0;
            }
            Area_ChimeraDrawDot((Actor*)drop);
            alive = 1;
        }
        drop++;
        i++;
    } while (i < AREA_DROP_COUNT);
    return alive;
}

/* func_801F3474 */
MATCH static void Area_ChimeraClearDots(void) {
    s32               i;
    AreaDropParticle* p;

    p = AREA_DROP_ROWS;
    i = 0;
    do {
        p->header.active = 0;
        i += 1;
        p += 1;
    } while ((i & HALF_MASK) < 0x80U);
}

/* The shared area.h gives this symbol no arguments; this image's function reads four. */
#define Area_ChimeraInitDots Area_SharedVoidProto
#undef Area_ChimeraInitDots

/* func_801F34A0 */
MATCH static void Area_ChimeraInitDots(u16 start, u16 end, Vec3S32* from, Vec3S32* to) {
    AreaDropParticle* particle;
    u16               slot;

    particle = &AREA_DROP_ROWS[start];
    for (slot = start; slot < end; slot++) {
        particle->pos.vx = ((RANDOM_MASK(0xFFF) << 8) % (to->x - from->x)) + from->x;
        particle->pos.vz = ((RANDOM_MASK(0xFFF) << 16) % (to->z - from->z)) + from->z;
        particle->pos.vy = from->y;
        setVector(&particle->velocity, 0, RANDOM_MASK(0xFFF) * 4 + AREA_DROP_SPEED, 0);
        particle->header.active = 1;
        particle->header.type   = 0;
        particle->header.life   = RANDOM_MASK(0x7) + AREA_SPARK_LIFE_BASE;
        particle->header.shade  = AREA_SPARK_SHADE;
        particle++;
    }
}

/* func_801F3628 */
MATCH static void Area_ChimeraFloorUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaChimeraFloorStepHandlers, SELF(Actor)->header.step);
}

/* func_801F366C */
MATCH static void Area_AdvanceActorStepOp(void) {
    SELF(Actor)->header.step += 1;
}

/* func_801F368C */
MATCH static void Area_ChimeraFloorWait(void) {
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 14)) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    Area_ChimeraDrawFloor(0x80, 0);
}

/* func_801F36F0 */
MATCH static void Area_ChimeraFloorFade(void) {
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 16) {
        Actor_Clear();
    }
    Area_ChimeraDrawFloor(0x80 - (SELF(Actor)->timer << 3), SELF(Actor)->timer << 3);
}

/* Draws a pulsing textured square on every other cell of columns 3..13, rows 0x71..0x76. */
/* func_801F3768 */
MATCH static void Area_ChimeraDrawFloor(s32 shade, s32 rise) {
    POLY_FT4* prim;
    s32       row;
    s32       col;
    s32       size;
    long      depth;
    long      flag;
    s32       cell_x;
    s32       cell_y;
    s32       u;

    for (row = 0x71; row < 0x77; row++) {
        for (col = 3; col < 14; col++) {
            if ((row + col) & 1) {
                continue;
            }
            setVector(&SPAD(0u)->vectors[0], (col - 0x80) << 7, ((row - 0x80) << 7) - rise * 2,
                      ((row - 0x80) << 4) + 0x90);
            RotTransPers(g_ScratchPadVectors, (long*)g_ScratchPad.screen, &depth, &flag);
            prim = GFX_CURSOR(POLY_FT4);
            size = abs(3 - ((g_FrameCount / 3 + (row + col)) & 7)) + 0x18;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            setXYWH(prim, g_ScratchPad.screen[0] - size, g_ScratchPad.screen[1] - size, size * 2, size * 2);
            PSX_SET_SEMI_TRANSPARENT(prim);
            u = 0xE0;
            setUVWH(prim, u, 0x30, 0x1F, 0x1F);
            cell_x      = TO_COORD(col);
            cell_y      = TO_COORD(row);
            prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100);
            prim->clut  = getClut(160, 483);
            setRGB0(prim, shade / 2, shade, shade / 2);
            Area_CellAddPrim(cell_x, cell_y, 1, sizeof(POLY_FT4));
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageShowPartySlot0.inc.c"

/* func_801F3AA4 */
#include "overlays/area/shared/Area_ShowPartyMessage1.inc.c"

/* func_801F3B68 */
#include "overlays/area/shared/Area_ShowPartyMessage2.inc.c"

/* func_801F3C2C */
MATCH static void Area_ShowPartyMessage3(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(3, i, j);
}

/* func_801F3CF0 */
MATCH static u8 Area_ShowPartyMessage4(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(4, i, j);
}

MATCH static void func_801F3DB4(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(5, i, j);
}

/* func_801F3E78 */
MATCH static void Area_ShowPartyMessage6(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(6, i, j);
}

/* func_801F3F3C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

MATCH void func_801F3F80(void) {
    SELF(Actor)->counter = 4;
    SELF(Actor)->vars[1] = 1;
    g_CurrentActor->script_cursor -= 2;
}

MATCH static void func_801F3FC0(void) {
    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->pos.x.fixed += D_801F4A88[SELF(Actor)->counter & 0xF] << 11;
        SELF(Actor)->pos.y.fixed -= D_801F4A88[SELF(Actor)->counter & 0xF] << 11;
        SELF(Actor)->counter -= 1;
        g_CurrentActor->script_cursor -= 2;
    } else {
        SELF(Actor)->vars[1] = 0;
    }
}

MATCH static void func_801F4050(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x92;
        g_SpawnedActors[actor_index].screen_y     = -0x1E;
        g_SpawnedActors[actor_index].draw_layer   = 6;
        g_SpawnedActors[actor_index].screen_x     = 0;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SkipScriptIfAdultRyu.inc.c"

/* func_801F4164 */
MATCH void Area_ChimeraEvent(void) {
    s8* state;

    state = (s8*)&g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            Scene_SetupParty(0);
            *state = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x24) {
                SYS_SetFlag(state + 0x63C, 85);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(6), TO_COORD(63),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                *state = 0x1E;
            }
            break;
    }
}

/* func_801F41F4 */
MATCH s32 Area_MyriaChimeraStepHook(s32 entry_x, s32 entry_y) {
    if (g_GameArea.cell_type == 4) {
        if ((((entry_y == TO_COORD(112) + COORD_HALF) || (entry_y == TO_COORD(115) + COORD_HALF)) &&
             (((entry_x >> 0x10) - 3) < 3U)) ||
            ((entry_x == TO_COORD(2) + COORD_HALF) && (((entry_y >> 0x10) - 113) < 3U)) ||
            ((entry_x == TO_COORD(5) + COORD_HALF) && (((entry_y >> 0x10) - 113) < 3U))) {
            if (Item_VitalHas(VITAL_ITEM_CARD_KEY_B) != 0) {
                Scene_StartEvent(0x33, 0);
                return 1;
            }
        } else if (!((entry_x == TO_COORD(13) + COORD_HALF) && (((entry_y >> 0x10) - 113) < 2U) &&
                     (Item_VitalHas(VITAL_ITEM_CARD_KEY_B) == 0))) {
            return 0;
        }
        Game_SetScriptActive();
        g_ScenarioState.step     = 5;
        g_ScenarioState.sub_step = 0x14;
        return 1;
    }
    return 0;
}

/* D_801F431C */
Callback g_AreaChimeraShardsModeHandlers[3] = {func_801F2C48, Area_ChimeraShardsFall, Area_ClearActor};

TriangleOffset D_801F4328[235] = {
    {0xFFFD, 0x0004, 0x0003, 0x0006},
    {0x0000, 0x0007, 0x0008, 0x0000},
    {0x0004, 0x0000, 0xFFFD, 0x0004},
    {0x0000, 0x0007, 0x0006, 0x0002},
    {0xFFFB, 0x0002, 0x0001, 0x0004},
    {0x0000, 0x0003, 0x0002, 0x0000},
    {0x0008, 0x0000, 0xFFFB, 0x0007},
    {0xFFFE, 0x0006, 0x0005, 0x0004},
    {0x366C, 0x801F, 0x368C, 0x801F},
    {0x36F0, 0x801F, 0x710E, 0x00AA},
    {0x0200, 0x8F80, 0x0201, 0x0003},
    {0x810E, 0x00AA, 0x0300, 0x0480},
    {0x0201, 0x0003, 0x7904, 0x0101},
    {0x8000, 0x0002, 0x8302, 0x0287},
    {0x1D62, 0x0000, 0x08F0, 0xF004},
    {0x0E00, 0x02F1, 0x750F, 0x1B02},
    {0x0101, 0x0405, 0x7205, 0x0204},
    {0x0800, 0xFFFF, 0x0001, 0xF1FE},
    {0x0C0D, 0x0200, 0x00BB, 0x0101},
    {0x0705, 0x7205, 0x0204, 0x4800},
    {0x0180, 0xFE03, 0x02F1, 0xE00E},
    {0x0018, 0x0000, 0x5500, 0xFEFE},
    {0x0CF1, 0xB155, 0x0400, 0x7200},
    {0x0204, 0x0000, 0x0200, 0xFF00},
    {0xFEFF, 0xFFFE, 0x00FF, 0x0000},
    {0x00F4, 0x0040, 0x14A1, 0x00BB},
    {0x6401, 0xDE10, 0xA107, 0xDE19},
    {0xA207, 0x00B9, 0xA101, 0x911B},
    {0x3C00, 0x060E, 0x0000, 0x0EFD},
    {0x0000, 0xEE01, 0x1DA1, 0x09B2},
    {0x030E, 0x0100, 0xA1A2, 0x0E1F},
    {0x0000, 0xA101, 0xE600, 0x0000},
    {0xFEF4, 0x0160, 0x10AD, 0x02B2},
    {0xFCF4, 0x1060, 0x24AC, 0xFAF4},
    {0x1060, 0x00FF, 0xA1FF, 0xE601},
    {0x43EC, 0x801F, 0x43F0, 0x801F},
    {0x4428, 0x801F, 0x443C, 0x801F},
    {0x00C3, 0x0201, 0x0733, 0x8080},
    {0x0403, 0x0005, 0x0733, 0x8080},
    {0x0706, 0x0208, 0x09C3, 0x0A0A},
    {0x07F8, 0x0000, 0x3810, 0x08AC},
    {0x5F5F, 0x10AC, 0x00FF, 0x0000},
    {0xF882, 0x0007, 0x1001, 0xAD38},
    {0x8308, 0x00FF, 0xF882, 0x0007},
    {0x1002, 0xAD38, 0x8308, 0x00FF},
    {0x00A0, 0x000D, 0x0000, 0x8200},
    {0x0D48, 0x000D, 0x8081, 0x8C83},
    {0x9F92, 0x918C, 0x5310, 0xA1A2},
    {0x0D02, 0x8007, 0x007E, 0x1E18},
    {0x8C1E, 0x9F93, 0x07C8, 0xDE02},
    {0xD900, 0x62A2, 0xE453, 0x0253},
    {0x01FC, 0x090E, 0x0100, 0x183A},
    {0xA1E4, 0x8C04, 0x9F92, 0x02C8},
    {0xDE82, 0xD901, 0xA1A2, 0x9406},
    {0x2305, 0xC89F, 0x8203, 0xC85F},
    {0x0207, 0xC85F, 0x8201, 0x6354},
    {0xE454, 0x6354, 0xE454, 0x0254},
    {0x01F8, 0xA1A2, 0xDE08, 0xD902},
    {0x05C8, 0x5F82, 0x5F5F, 0xA25F},
    {0x938C, 0xDE9F, 0xD903, 0x62A2},
    {0xE453, 0x8553, 0x00A0, 0x00D8},
    {0x000D, 0x0000, 0xA100, 0x0D02},
    {0x8005, 0x007D, 0x1D18, 0x8C1D},
    {0x9F93, 0x03C8, 0xA182, 0x6203},
    {0xE453, 0x0253, 0x01FC, 0x090E},
    {0x0100, 0x183A, 0xA1E4, 0x8C04},
    {0x9F92, 0x05A1, 0x03C8, 0xA182},
    {0x8C07, 0x9F94, 0x09A1, 0x938C},
    {0xA19F, 0x620A, 0xE453, 0xA153},
    {0xEF00, 0x0000, 0x000D, 0x0000},
    {0xA100, 0x0D02, 0x8009, 0x007E},
    {0x1E18, 0x8C1D, 0x9F93, 0x07C8},
    {0xA102, 0x6203, 0xE453, 0x0253},
    {0x01FC, 0x090E, 0x0100, 0x183A},
    {0x8CE4, 0x9F91, 0xA1A2, 0xC805},
    {0x0207, 0xA1A2, 0x8C07, 0x9F94},
    {0xA1A2, 0x8C09, 0x9F93, 0x0AA1},
    {0x5362, 0x53E4, 0x00A1, 0x00EF},
    {0x00A0, 0x000D, 0x0000, 0x4800},
    {0x01A1, 0x0D0D, 0x7400, 0xA100},
    {0xC803, 0x8201, 0x04DE, 0xA0D9},
    {0x6214, 0xE453, 0x0253, 0x01FC},
    {0x8CA2, 0x9F93, 0x16A1, 0x00C8},
    {0xA202, 0x18A1, 0x07C8, 0xA202},
    {0x1AA1, 0x5364, 0x53E4, 0x5363},
    {0x53E4, 0xF802, 0xDE01, 0xD905},
    {0x82A2, 0x50A2, 0xA283, 0x1EA1},
    {0x958C, 0xA19F, 0x8500, 0xFFD8},
    {0x000D, 0x0000, 0x4800, 0x01A1},
    {0x0C0D, 0x7280, 0xA180, 0xC802},
    {0x0205, 0xA1A2, 0x8C15, 0x9F93},
    {0x06C8, 0xA282, 0x17A1, 0x07C8},
    {0xA282, 0x1AA1, 0x5364, 0x53E4},
    {0x5363, 0x53E4, 0xF802, 0xA101},
    {0x821B, 0x8350, 0x1EA1, 0x958C},
    {0xA19F, 0xEF00, 0x00FF, 0x0000},
    {0x000D, 0x0000, 0x4800, 0x01A1},
    {0x0C0D, 0x7080, 0xA180, 0xC802},
    {0x0205, 0x15A1, 0x938C, 0xC89F},
    {0x8206, 0x17A1, 0x07C8, 0xA182},
    {0x641A, 0xE453, 0x6353, 0xE453},
    {0x0253, 0x01F8, 0x1BA1, 0x5082},
    {0xA183, 0x8C1E, 0x9F95, 0x00A1},
    {0xFFEF, 0x0000, 0x5465, 0xA1A2},
    {0xE402, 0x8C54, 0x9F93, 0x5263},
    {0x52E4, 0x5264, 0x52E4, 0xF802},
    {0xDE01, 0xD906, 0xDEA2, 0x0109},
    {0x0040, 0x0093, 0x9F28, 0x00A0},
    {0x000A, 0x00A1, 0x00EF, 0x0000},
    {0x03A1, 0x09DE, 0x4001, 0x9300},
    {0x2800, 0xA09F, 0x0A00, 0xA100},
    {0xEF00, 0x0000, 0x4450, 0x801F},
    {0x4454, 0x801F, 0x445C, 0x801F},
    {0x4464, 0x801F, 0x4468, 0x801F},
    {0x4478, 0x801F, 0x4484, 0x801F},
    {0x4490, 0x801F, 0x4510, 0x801F},
    {0x4554, 0x801F, 0x4598, 0x801F},
    {0x45E8, 0x801F, 0x4628, 0x801F},
    {0x4664, 0x801F, 0x4690, 0x801F},
    {0x02E8, 0x01A1, 0x1717, 0x1E1F},
    {0x01E3, 0x5F5F, 0xA1A2, 0x3F03},
    {0x00EF, 0x0000, 0x00A0, 0x02E8},
    {0x01F2, 0xA212, 0x02A1, 0xA085},
    {0xD800, 0x0000, 0x02E8, 0x07FA},
    {0xFF11, 0xA200, 0x13E3, 0x03FA},
    {0xFF06, 0xA200, 0x00EF, 0x0000},
    {0x46E0, 0x801F, 0x46F4, 0x801F},
    {0x4704, 0x801F, 0x0EF9, 0x02F1},
    {0xD00E, 0x0000, 0xD012, 0x8008},
    {0xFD05, 0x00D0, 0xFFFF, 0xFFFE},
    {0x00D0, 0xFFFF, 0x08D0, 0x0680},
    {0x00FF, 0x0000, 0x4724, 0x801F},
    {0x4738, 0x801F, 0x0004, 0x0040},
    {0xFFC0, 0xFFB0, 0x0040, 0xFF50},
    {0xFFB0, 0x00B0, 0xFFC0, 0xFFB0},
    {0x00B0, 0xFF50, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xE00E, 0xEF0E},
    {0xE000, 0xEF00, 0x0004, 0x0040},
    {0xFF50, 0x0000, 0x00B0, 0xFF50},
    {0x0000, 0x0040, 0xFF50, 0xFFB0},
    {0x00B0, 0xFF50, 0xFFB0, 0x0000},
    {0xF000, 0x0000, 0xFB0D, 0xFB00},
    {0xF00D, 0xF000, 0x0004, 0xFFC0},
    {0xFFC0, 0xFFB0, 0xFF50, 0xFFC0},
    {0xFFB0, 0xFFC0, 0xFF50, 0xFFB0},
    {0xFF50, 0xFF50, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xE020, 0xE02F},
    {0xEF20, 0xEF2F, 0x0004, 0xFFC0},
    {0xFF50, 0x0000, 0xFFC0, 0xFF50},
    {0xFFB0, 0xFF50, 0xFF50, 0x0000},
    {0xFF50, 0xFF50, 0xFFB0, 0x0000},
    {0xF000, 0x0000, 0xFB21, 0xF021},
    {0xFB2F, 0xF02F, 0x0004, 0xFFC0},
    {0xFFC0, 0xFFB0, 0xFFC0, 0xFF50},
    {0xFFB0, 0x0040, 0xFFC0, 0xFFB0},
    {0x0040, 0xFF50, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xE020, 0xEF20},
    {0xE00E, 0xEF0E, 0x0004, 0x00B0},
    {0x0040, 0xFFB0, 0x0040, 0x0040},
    {0xFFB0, 0x00B0, 0xFFC0, 0xFFB0},
    {0x0040, 0xFFC0, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xD000, 0xD00E},
    {0xE000, 0xE00E, 0x0004, 0xFF50},
    {0x0040, 0xFFB0, 0xFF50, 0xFFC0},
    {0xFFB0, 0xFFC0, 0x0040, 0xFFB0},
    {0xFFC0, 0xFFC0, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xD02F, 0xE02F},
    {0xD020, 0xE020, 0x0004, 0xFF50},
    {0xFF50, 0x0000, 0xFF50, 0xFF50},
    {0xFFB0, 0xFF50, 0xFFC0, 0x0000},
    {0xFF50, 0xFFC0, 0xFFB0, 0xF000},
    {0x0000, 0x0000, 0xFB30, 0xF030},
    {0xFB3F, 0xF03F, 0x0004, 0xFFC0},
    {0xFF50, 0x0000, 0x0040, 0xFF50},
    {0x0000, 0xFFC0, 0xFF50, 0xFFB0},
    {0x0040, 0xFF50, 0xFFB0, 0x0000},
    {0xF000, 0x0000, 0xFB21, 0xFB0D},
    {0xF021, 0xF00D, 0x0004, 0x0040},
    {0x0040, 0xFFB0, 0xFFC0, 0x0040},
    {0xFFB0, 0x0040, 0xFFC0, 0xFFB0},
    {0xFFC0, 0xFFC0, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xD00E, 0xD020},
    {0xE00E, 0xE020, 0x0004, 0xFF50},
    {0x0040, 0x0000, 0xFF50, 0xFFC0},
    {0x0000, 0xFF50, 0x0040, 0xFFB0},
    {0xFF50, 0xFFC0, 0xFFB0, 0xF000},
    {0x0000, 0x0000, 0xFB4F, 0xFB3F},
    {0xF04F, 0xF03F, 0x0004, 0x0040},
    {0x00B0, 0xFFB0, 0x0040, 0x0040},
    {0xFFB0, 0x00B0, 0x00B0, 0xFFB0},
    {0x00B0, 0x0040, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xC00E, 0xD00E},
    {0xC000, 0xD000, 0x0004, 0xFFC0},
    {0x00B0, 0xFFB0, 0xFF50, 0x00B0},
    {0xFFB0, 0xFFC0, 0x0040, 0xFFB0},
    {0xFF50, 0x0040, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xC020, 0xC02F},
    {0xD020, 0xD02F, 0x0004, 0xFFC0},
    {0x00B0, 0xFFB0, 0xFFC0, 0x0040},
    {0xFFB0, 0x0040, 0x00B0, 0xFFB0},
    {0x0040, 0x0040, 0xFFB0, 0x0000},
    {0x0000, 0xF000, 0xC020, 0xD020},
    {0xC00E, 0xD00E, 0x0004, 0xFF50},
    {0x0040, 0x0000, 0xFF50, 0x0040},
    {0xFFB0, 0xFF50, 0x00B0, 0x0000},
    {0xFF50, 0x00B0, 0xFFB0, 0xF000},
    {0x0000, 0x0000, 0xFB4F, 0xF04F},
    {0xFB5F, 0xF05F, 0x000F, 0x2001},
    {0x474C, 0x801F, 0x0000, 0xFFC0},
    {0xFFC0, 0xFFB0, 0x0060, 0xFFC0},
    {0x0050, 0x0060, 0xFFC0, 0x0000},
    {0x39E0, 0x801F, 0x3AA4, 0x801F},
    {0x3B68, 0x801F, 0x3C2C, 0x801F},
    {0x3CF0, 0x801F, 0x3DB4, 0x801F},
    {0x3E78, 0x801F, 0x3F3C, 0x801F},
    {0x4050, 0x801F, 0x4124, 0x801F},
    {0x439C, 0x801F, 0x4744, 0x801F},
    {0x49A4, 0x801F, 0x49AC, 0x801F},
    {0x4440, 0x801F, 0x46A4, 0x801F},
    {0x46B4, 0x801F, 0x4718, 0x801F},
    {0x4374, 0x801F, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x438C, 0x801F},
    {0x0101, 0x0000, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x49C0, 0x801F},
    {0x0000, 0x0000, 0x0408, 0x0502},
    {0x0002, 0x0003, 0x0004, 0x0005},
    {0x0205, 0x0804, 0x0006, 0x0007},
    {0x0008, 0x0009, 0x0408, 0x0502},
    {0x000A, 0x000B, 0x000C, 0x000D},
    {0x0205, 0x0804, 0x000E, 0x000F},
    {0x0010, 0x0011, 0x0508, 0x0402},
    {0x0014, 0x0015, 0x0016, 0x0017},
    {0x0204, 0x0805, 0x0018, 0x0019},
    {0x001A, 0x001B, 0x0504, 0x0208},
    {0x001E, 0x001F, 0x0020, 0x0021}
};

/* D_801F4A80 */
Callback g_AreaSubStepHandlers[2] = {func_801F3F80, func_801F3FC0};

s8 D_801F4A88[16] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};
