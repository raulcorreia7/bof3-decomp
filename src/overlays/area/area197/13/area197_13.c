/* area197: one source file; the bytes show no boundary inside this image. */
#include "area197_13.h"
#include "area/map.h"

static void Area_ChimeraClearChips(void);
static void Area_ChimeraClearDots(void);
static void Area_ChimeraInitChips(u16 start, u16 end, Vec3S32* from, Vec3S32* to);
static s32  Area_ChimeraMoveChips(void);
static s32  Area_ChimeraMoveDots(void);
static void Area_ChimeraDrawFloor(s32 shade, s32 rise);

/* func_801F2C04 */
MATCH static s32 Area_ChimeraShardsRun(void) {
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
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2E74 */
MATCH static void Area_ChimeraDrawChip(SparkParticle* spark) {
    POLY_F3* poly;
    /* FAKE: retail reserves 16 more frame bytes than the two cell positions take; no statement uses them. */
    FAKE_STACK_PADS(u8, 16);

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK, NULL);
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
    spark = MEM_PTR(SparkParticle, AREA_WORK);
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

    p = (s8*)AREA_WORK;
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

    particle = &((SparkParticle*)AREA_WORK)[start];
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
        Coord cell_y = {actor->vars[0]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, -2, sizeof(DR_MODE));
    }

    tile = GFX_CURSOR(TILE_1);
    SetTile1(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    Camera_ProjectPoint(&actor->vel.z, (DVECTOR*)&tile->x0);
    setRGB0(tile, 0, actor->work[0], actor->work[0]);
    {
        Coord cell_x = {actor->vel.z};
        Coord cell_y = {actor->vars[0]};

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
    drop  = MEM_PTR(AreaDropParticle, AREA_DROP_ROWS);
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
    s32 i;
    s8* p;

    p = (s8*)0x800E5C00u;
    i = 0;
    do {
        *p = 0;
        i += 1;
        p += 0x24;
    } while ((i & HALF_MASK) < 0x80U);
}

/* The shared area.h gives this symbol no arguments; this image's function reads four. */
#define Area_ChimeraInitDots Area_SharedVoidProto
#undef Area_ChimeraInitDots

/* func_801F34A0 */
MATCH static void Area_ChimeraInitDots(u16 start, u16 end, Vec3S32* from, Vec3S32* to) {
    AreaDropParticle* particle;
    u16               slot;

    particle = &((AreaDropParticle*)AREA_DROP_ROWS)[start];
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
MATCH static void Area_ChimeraFloorRun(void) {
    SYS_DISPATCH_BYTE(g_AreaChimeraFloorHandlers, SELF(Actor)->header.step);
}

/* func_801F366C */
MATCH static void Area_AdvanceActorStepOp(void) {
    SELF(Actor)->header.step += 1;
}

/* func_801F368C */
MATCH static void Area_ChimeraFloorWait(void) {
    if (SYS_TestFlag(g_SceneFlagRows[SCENARIO_DESERT_OF_DEATH], 14)) {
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
            SPAD(0u)->vectors[0].vx = (col - 0x80) << 7;
            SPAD(0u)->vectors[0].vy = ((row - 0x80) << 7) - rise * 2;
            SPAD(0u)->vectors[0].vz = ((row - 0x80) << 4) + 0x90;
            RotTransPers(g_ScratchPadVectors, (long*)D_1F800034, &depth, &flag);
            prim = GFX_CURSOR(POLY_FT4);
            size = abs(3 - ((g_FrameCount / 3 + (row + col)) & 7)) + 0x18;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            setXYWH(prim, D_1F800034[0] - size, D_1F800034[1] - size, size * 2, size * 2);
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

MATCH static void UI_MessageShowParty(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(0, i, j);
}

/* func_801F3AA4 */
MATCH static void Area_ShowPartyMessage1(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(1, i, j);
}

/* func_801F3B68 */
MATCH static void Area_ShowPartyMessage2(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(2, i, j);
}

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
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[1]);
}

MATCH void func_801F3F80(void) {
    SELF(Actor)->counter = 4;
    SELF(Actor)->work[1] = 1;
    g_CurrentActor->unk_7E -= 2;
}

MATCH static void func_801F3FC0(void) {
    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->pos.x.fixed += D_801F4A88[SELF(Actor)->counter & 0xF] << 11;
        SELF(Actor)->pos.y.fixed -= D_801F4A88[SELF(Actor)->counter & 0xF] << 11;
        SELF(Actor)->counter -= 1;
        g_CurrentActor->unk_7E -= 2;
    } else {
        SELF(Actor)->work[1] = 0;
    }
}

MATCH static void func_801F4050(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x92;
        g_SpawnedActors[actor_index].screen_y     = -0x1E;
        g_SpawnedActors[actor_index].unk_29       = 6;
        g_SpawnedActors[actor_index].screen_x     = 0;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}

#include "overlays/area/shared/Area_SkipScriptIfAdultRyu.h"

/* func_801F4164 */
MATCH void Area_ChimeraEvent(void) {
    s8* state;

    state = (s8*)&g_SceneEventState.step;
    switch (*state) {
        case 0:
            Scene_SetupParty(0);
            *state = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x24) {
                SYS_SetFlag(state + 0x63C, 85);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(6), TO_COORD(63), AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                *state = 0x1E;
            }
            break;
    }
}

/* func_801F41F4 */
MATCH s32 Area_MyriaChimeraStepHook(s32 entry_x, s32 entry_y) {
    if (g_GameCellType == 4) {
        if ((((entry_y == TO_COORD(112) + COORD_HALF) || (entry_y == TO_COORD(115) + COORD_HALF)) && (((entry_x >> 0x10) - 3) < 3U)) ||
            ((entry_x == TO_COORD(2) + COORD_HALF) && (((entry_y >> 0x10) - 113) < 3U)) || ((entry_x == TO_COORD(5) + COORD_HALF) && (((entry_y >> 0x10) - 113) < 3U))) {
            if (Item_VitalHas(VITAL_ITEM_CARD_KEY_B) != 0) {
                Scene_StartEvent(0x33, 0);
                return 1;
            }
        } else if (!((entry_x == TO_COORD(13) + COORD_HALF) && (((entry_y >> 0x10) - 113) < 2U) && (Item_VitalHas(VITAL_ITEM_CARD_KEY_B) == 0))) {
            return 0;
        }
        Game_SetScriptActive();
        g_ScenarioState.state_04 = 5;
        g_ScenarioState.step     = 0x14;
        return 1;
    }
    return 0;
}
