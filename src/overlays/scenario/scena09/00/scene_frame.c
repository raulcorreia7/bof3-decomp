/* scena09: scene modes. */
#include "scena09_00.h"
#include "menu/save_data.h"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

/* func_801F75BC */

/* D_801FE384 */
PORT(const)
Callback       g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {(Callback)Scene_SparkInit,
                                                                                (Callback)Scene_SparkUpdate};
/* D_801FE38C */
TriangleOffset g_SceneSparkOffsets[SCENA09_SPARK_OFFSETS_COUNT] ALIGNED(4)   = {
    {65534, 3, 4,     3},
    {0,     6, 5,     0},
    {4,     0, 65533, 4},
    {0,     7, 6,     2},
    {65531, 2, 1,     4},
    {0,     3, 2,     0},
    {8,     0, 65531, 7},
    {2,     6, 5,     4}
};
/* D_801FE3CC */
ScenarioHandlers g_Scenario09Handlers ALIGNED(4) = {
    Scene_RunFrame,
    Scene_DispatchActor,
    Scene_Scenario9TestStepTrigger,
    Scene_CheckNever,
    Scene_Scenario9TestCellTrigger,
};

static s32 Scene_SparkStep(void);

/* func_801F7574 */
static void Scene_SparkClear(void);
/* func_801F76D0 */
static void Scene_SparkSpawn(void);

/* func_801F73A0 */
MATCH void Scene_SparkInit(void) {
    Scene_SparkClear();
    Scene_SparkSpawn();
    SELF(Actor)->timer = 0xFF;
    SELF(Actor)->header.mode++;
}

/* func_801F73F0 */
MATCH void Scene_SparkUpdate(void) {
    if (!(Scene_SparkStep() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F7424 */
MATCH static void Scene_SparkDraw(SparkParticle* particle) {
    POLY_F3* poly;
    /* FAKE: retail reserves 16 more frame bytes than the two cell positions take; no statement uses them. */
    FAKE_STACK_PADS(u8, 16);

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0,
                GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK, NULL);
    {
        Coord cell_x = {particle->pos.vx};
        Coord cell_y = {particle->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
    }
    poly = GFX_CURSOR(POLY_F3);
    SetPolyF3(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    Camera_ProjectPoint(&particle->pos.vx, POLY_XY(poly, 0));
    poly->x1 = poly->x0 + g_SceneSparkOffsets[particle->frame].dx1;
    poly->y1 = poly->y0 + g_SceneSparkOffsets[particle->frame].dy1;
    poly->x2 = poly->x0 + g_SceneSparkOffsets[particle->frame].dx2;
    poly->y2 = poly->y0 + g_SceneSparkOffsets[particle->frame].dy2;
    setRGB0(poly, 0, particle->header.shade, particle->header.shade);
    {
        Coord cell_x = {particle->pos.vx};
        Coord cell_y = {particle->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, -2, sizeof(POLY_F3));
    }
}

/* func_801F7574 */
MATCH static void Scene_SparkClear(void) {
    SparkParticle* particle;
    u8             i;

    particle = SCENE_SPARK_POOLS[SELF(Actor)->vars[3]];
    for (i = 0; i < SCENE_SPARK_COUNT; i++, particle++) {
        particle->header.active = 0;
    }
}

/* func_801F75BC */
MATCH static s32 Scene_SparkStep(void) {
    MATRIX         camera;
    SparkParticle* particle;
    u8             i;
    u8             life;
    s32            alive;

    Camera_SetMatrix(&camera);
    alive    = 0;
    particle = SCENE_SPARK_POOLS[SELF(Actor)->vars[3]];
    for (i = 0; i < SCENE_SPARK_COUNT; particle++, i++) {
        if (particle->header.active == 0) {
            continue;
        }
        particle->pos.vx += particle->velocity.vx;
        particle->pos.vy += particle->velocity.vy;
        particle->pos.vz += particle->velocity.vz;
        particle->velocity.vz -= 0x40000;
        particle->header.shade -= 4;
        particle->frame       = RANDOM_MASK(7);
        life                  = particle->header.life - 1;
        particle->header.life = life;
        if (life == 0) {
            particle->header.active = 0;
        }
        Scene_SparkDraw(particle);
        alive = 1;
    }
    return alive;
}

/* func_801F76D0 */
MATCH static void Scene_SparkSpawn(void) {
    SparkParticle* spark;
    u8             mode;
    u8             i;

    FAKE_STACK_PADS(u8, 0x20); /* FAKE: retail reserves 32 unused stack bytes. */
    mode  = SELF(Actor)->vars[3];
    spark = SCENE_SPARK_POOLS[mode];
    i     = 0;
    do {
        if (SELF(Actor)->vars[3] == 0) {
            setVector(&spark->pos, (RANDOM_MASK(0x1FF) << 8) + 0x120000, (RANDOM_MASK(0x1FF) << 8) + 0x2E8000,
                      TO_COORD(2112) - (Shl32(spark->pos.vx - 0x120000, 7)));
            setVector(&spark->velocity, (spark->pos.vx - 0x130000) >> 4, (spark->pos.vy - 0x2F8000) >> 4,
                      Shl32(-RANDOM_MASK(0xFF), 5));
            spark->velocity.vx -= 0x800;
        } else {
            setVector(&spark->pos, (RANDOM_MASK(0x1FF) << 8) + 0x78000, (RANDOM_MASK(0x1FF) << 8) + 0x318000,
                      TO_COORD(2112) - (Shl32(spark->pos.vy - 0x318000, 7)));
            setVector(&spark->velocity, (spark->pos.vx - 0x88000) >> 4, (spark->pos.vy - 0x328000) >> 4,
                      Shl32(-RANDOM_MASK(0xFF), 5));
            spark->velocity.vy = -0x800;
        }
        spark->header.active = 1;
        spark->header.life   = 0x18;
        spark->header.type   = 0;
        spark->header.shade  = 0x60;
        spark->frame         = RANDOM_MASK(7);
        spark++;
        i++;
    } while (i < 32);
}

/* func_801F78D0 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F790C */
MATCH void Scene_ModeStart(void) {
    g_ScenarioMode = 1;
}

/* starts the scene events of the area and cell the party enters */
/* func_801F7920 */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameAreaId == AREA_ID_WYNDIA_LOWER) {
        if (SYS_TestFlag(g_SceneFlags, 0x2E) && !SYS_TestFlag(g_SceneFlags, 0x2F)) {
            Game_SetScriptActive();
            SYS_SetFlag(PORT_EXPR(g_Scenario2Flags + 0x20, g_SaveData.scene_flag_rows[6]), 0x3E);
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x2F);
            g_ScenarioState.step     = 0xF;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    Game_ScenarioDispatch(2);
                    Scene_RunScenario(0xA);
                    break;
                case 8:
                    Game_ScenarioDispatch(2);
                    Game_ScenarioDispatch(7);
                    Scene_RunScenario(0xB);
                    break;
                case 9:
                    Game_ScenarioDispatch(2);
                    Game_ScenarioDispatch(8);
                    Scene_RunScenario(0xB);
                    break;
                case 10:
                    Game_ScenarioDispatch(2);
                    Scene_RunScenario(0xC);
                    break;
                case 11:
                case 12:
                    break;
                case 13:
                    Game_ScenarioDispatch(7);
                    Scene_RunScenario(0xA);
                    break;
                case 14:
                    Game_ScenarioDispatch(8);
                    Scene_RunScenario(0xA);
                    break;
                case 15:
                    break;
                case 16:
                    Game_ScenarioDispatch(7);
                    Game_ScenarioDispatch(8);
                    Scene_RunScenario(0xB);
                    break;
                case 17:
                    Game_ScenarioDispatch(7);
                    Scene_RunScenario(0xC);
                    break;
                case 18:
                    Game_ScenarioDispatch(8);
                    Scene_RunScenario(0xC);
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE) {
        if (!SYS_TestFlag(g_SceneFlags, 0x30)) {
            Area_ScrollStartRoute(2);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x36) && SYS_TestFlag(g_SceneFlags, 0x31) && g_GameCellType == 0 &&
            !SYS_TestFlag(g_SceneFlags, 0x34)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x46;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            g_ScriptVars[0]      = 0;
            g_ScenarioState.step = 0xF;
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE_BASEMENT) {
        if (!SYS_TestFlag(g_SceneFlags, 0x32)) {
            SYS_SetFlag(g_SceneFlags, 0x32);
            g_AreaDrawFlags = 0;
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x3C;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0xF;
        }
        if (g_ScriptVars[2] == 1 && SYS_TestFlag(g_SceneFlags, 0x38) && g_GameCellType == 0) {
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            g_AreaDrawFlags = 0;
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x6E;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0xF;
        }
    }
    if (g_GameAreaId == AREA_ID_CAMP_BEFORE_ANGEL_TOWER) {
        if (!SYS_TestFlag(g_SceneFlags, 0x2E)) {
            Area_ScrollStartRoute(2);
        }
    }
    if (g_GameAreaId == AREA_ID_YGGDRASIL_MASTER) {
        if (SYS_TestFlag(g_SceneFlags, 4) && !SYS_TestFlag(g_SceneFlags, 5)) {
            Game_SetScriptActive();
            g_AreaCameraRefreshCount = 2;
            g_ScenarioState.step     = 3;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScriptVars[0]          = 0;
            g_AreaCameraOffsetZ += 0xA80;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    Game_ScenarioDispatch(1);
                    Scene_RunScenario(2);
                    break;
                case 8:
                    Game_ScenarioDispatch(2);
                    Scene_RunScenario(4);
                    break;
                case 9:
                case 11:
                case 12:
                    break;
                case 10:
                    Game_ScenarioDispatch(2);
                    Scene_RunScenario(3);
                    break;
                case 13:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(2);
                    break;
                case 14:
                case 16:
                    break;
                case 15:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(3);
                    break;
                case 17:
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_EYGNOCK_ROAD) {
        if (!SYS_TestFlag(g_SceneFlags, 0)) {
            g_AreaDrawFlags          = 0;
            g_ScenarioState.step     = 1;
            g_ScenarioState.sub_step = 0;
            g_ScriptVars[0]          = 0;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(0);
                    break;
                case 10:
                    break;
                case 15:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(1);
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_PLANT) {
        if (SYS_TestFlag(g_SceneFlags, 2) && !SYS_TestFlag(g_SceneFlags, 3)) {
            Area_ScrollStartRoute(2);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    Game_ScenarioDispatch(1);
                    Scene_RunScenario(2);
                    break;
                case 10:
                    Game_ScenarioDispatch(2);
                    Scene_RunScenario(3);
                    break;
                case 15:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(3);
                    break;
            }
        }
        if (SYS_TestFlag(g_SceneFlags, 6) && !SYS_TestFlag(g_SceneFlags, 7)) {
            g_AreaDrawFlags          = 0;
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 0;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
        }
        if (g_ScriptVars[2] == 1) {
            g_AreaDrawFlags          = 0;
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ += 0xB80;
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x1E)) {
            SYS_ClearFlag(g_SceneFlags, 0x11);
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_BASEMENT_TELEPORTER) {
        s32 phase = g_ScriptVars[2];

        switch (phase) {
            case 0:
            case 1:
                break;
            case 2:
                if (SYS_TestFlag(g_SceneFlags, 0x38) && g_GameCellType == 2) {
                    g_AreaDrawFlags = 0;
                    Game_SetScriptActive();
                    g_ScenarioState.sub_step = 0x78;
                    g_ScriptVars[0]          = 0;
                    g_ScenarioState.step     = 0xF;
                }
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_HIDDEN_FACTORY_ROOMS && g_GameCellType == 4) {
        if (!SYS_TestFlag(g_SceneFlags, 0x13)) {
            Game_SetScriptActive();
            g_ScenarioState.step        = 7;
            g_ScenarioState.sub_step    = 0;
            g_ScriptVars[0]             = 0;
            g_ScriptVars[1]             = 0;
            g_ScriptVars[2]             = 0;
            g_ScriptVars[3]             = 0;
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x96;
            }
            if (g_Game.members[0].pos.z.fixed <= TO_COORD(0x200)) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x95;
                }
            }
        } else if (g_Game.members[0].pos.z.fixed <= TO_COORD(0x200)) {
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x96;
            }
            if (g_Game.members[0].pos.z.fixed <= TO_COORD(0x200)) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x95;
                }
            }
        }
    }
    if (g_GameAreaId == AREA_ID_HIDDEN_FACTORY_HUGE_SLUG && g_GameCellType == 2 && SYS_TestFlag(g_SceneFlags, 0x3D) &&
        !SYS_TestFlag(g_SceneFlags, 0x16)) {
        g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
        g_AreaDrawFlags = 0;
        Game_SetScriptActive();
        g_ScenarioState.step     = 8;
        g_ScenarioState.sub_step = 0x1E;
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        SYS_SetFlag(g_SceneFlags, 0x16);
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_WORLD_MAP || g_GameAreaId == AREA_ID_MOMO_TOWER_WORLD_MAP ||
        g_GameAreaId == AREA_ID_RHAPALA_WORLD_MAP || g_GameAreaId == AREA_ID_YRAAL_WORLD_MAP ||
        g_GameAreaId == AREA_ID_DAUNA_WORLD_MAP) {
        g_ScriptVars[0] = 0;
        g_ScriptVars[1] = 0;
        g_ScriptVars[2] = 0;
        g_ScriptVars[3] = 0;
    }
    g_ScenarioState.mode = 2;
}

/* func_801F83D8 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F8414 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F841C */
MATCH void Scene_RunEygnockRoad(void) {
    u8* step = &g_ScenarioState.sub_step;

    switch (*step) {
        case 0:
            *step = 1;
            SYS_SetFlag(g_SceneFlags, 0);
            Game_RequestAreaChange(AREA_ID_EYGNOCK_ROAD, TO_COORD_HALF(31), TO_COORD(76),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            break;
        case 1:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            *step           = 2;
            break;
        case 2:
            if (*g_ScriptVars == 0x11) {
                SYS_SetFlag(g_SceneFlags, 1);
                Game_ClearScriptActive();
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C60[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FE3E0 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FE3EC */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_ModeIdle,           (Callback)Scene_RunEygnockRoad,   (Callback)Scene_RunPlantArrival,
    (Callback)Scene_RunYggdrasilMeet,   (Callback)Scene_RunPlantSwitches, (Callback)Scene_RunPlantTalk,
    (Callback)Scene_RunFactoryConsoles, (Callback)Scene_RunFactoryRooms,  (Callback)Scene_RunFactorySlug,
    (Callback)Scene_RunFactoryBoss,     (Callback)Scene_RunCastleTalk,    (Callback)Scene_RunAngelTower,
    (Callback)Scene_ModeIdleSlot14,     (Callback)Scene_ModeIdleSlot15,   (Callback)Scene_RunPlantCamp,
    (Callback)Scene_RunWyndiaEscape,    (Callback)Scene_RunRhapalaGate};
/* D_801FE430 */
u8 g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT] ALIGNED(4) = {0x00, 0x01, 0x00, 0xFF};
/* D_801FE434 */
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot0);
SCENE_ACTOR_THUNK_0(Scene_BeginPlantTalk);
SCENE_ACTOR_THUNK_0(Scene_BeginPlantPrompt);
SCENE_ACTOR_THUNK_0(Scene_BeginPlantSwitch);
SCENE_ACTOR_THUNK_0(Scene_BeginCastleTalk);
SCENE_ACTOR_THUNK_0(Scene_SkipCastleTalk);
SCENE_ACTOR_THUNK_0(Scene_ClearTriggerActor);
SCENE_ACTOR_THUNK_0(Scene_UnlockSecondConsole);
SCENE_ACTOR_THUNK_0(Scene_BeginFactoryRest);
SCENE_ACTOR_THUNK_0(Scene_UnlockThirdConsole);
SCENE_ACTOR_THUNK_0(Scene_MarkFactoryEvent);
SCENE_ACTOR_THUNK_0(Scene_UnlockFourthConsole);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot12);
SCENE_ACTOR_THUNK_0(Scene_BeginWyndiaIntro);
SCENE_ACTOR_THUNK_0(Scene_BeginCastleArrival);
SCENE_ACTOR_THUNK_0(Scene_BeginCastleMeeting);

SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot0),     SCENE_ACTOR_BIND(Scene_BeginPlantTalk),
    SCENE_ACTOR_BIND(Scene_BeginPlantPrompt),   SCENE_ACTOR_BIND(Scene_BeginPlantSwitch),
    SCENE_ACTOR_BIND(Scene_BeginCastleTalk),    SCENE_ACTOR_BIND(Scene_SkipCastleTalk),
    SCENE_ACTOR_BIND(Scene_ClearTriggerActor),  SCENE_ACTOR_BIND(Scene_UnlockSecondConsole),
    SCENE_ACTOR_BIND(Scene_BeginFactoryRest),   SCENE_ACTOR_BIND(Scene_UnlockThirdConsole),
    SCENE_ACTOR_BIND(Scene_MarkFactoryEvent),   SCENE_ACTOR_BIND(Scene_UnlockFourthConsole),
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot12),    SCENE_ACTOR_BIND(Scene_BeginWyndiaIntro),
    SCENE_ACTOR_BIND(Scene_BeginCastleArrival), SCENE_ACTOR_BIND(Scene_BeginCastleMeeting)};
/* D_801FE474 */
u8 g_SceneTriggerCells[SCENA09_TRIGGER_CELLS_COUNT] ALIGNED(4) = {
    0x75, 0x55, 0x2E, 0x07, 0x01, 0x75, 0x55, 0x2B, 0x07, 0x01, 0x75, 0x52, 0x30, 0x07, 0x01, 0x75, 0x52, 0x29,
    0x07, 0x01, 0x76, 0x41, 0x12, 0x07, 0x01, 0x76, 0x3C, 0x0D, 0x07, 0x01, 0x77, 0x4F, 0x43, 0x07, 0x01, 0x77,
    0x4F, 0x3F, 0x07, 0x01, 0x77, 0x4F, 0x3B, 0x07, 0x01, 0x77, 0x3C, 0x46, 0x07, 0x01, 0x77, 0x3C, 0x44, 0x07,
    0x01, 0x77, 0x48, 0x4C, 0x07, 0x01, 0x77, 0x0D, 0x0C, 0x05, 0x01, 0x27, 0x58, 0x0D, 0x01, 0x02, 0x00, 0x00};
s8 (*g_SceneTriggerHandlers[SCENA09_TRIGGER_HANDLERS_COUNT])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))Scene_CheckFirstConsole, (s8 (*)(void))(void (*)(void))Scene_CheckSecondConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckThirdConsole, (s8 (*)(void))(void (*)(void))Scene_CheckFourthConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckUpperDoor,    (s8 (*)(void))(void (*)(void))Scene_CheckLowerDoor,
    (s8 (*)(void))(void (*)(void))Scene_ReadFirstTerminal, (s8 (*)(void))(void (*)(void))Scene_ReadSecondTerminal,
    (s8 (*)(void))(void (*)(void))Scene_ReadThirdTerminal, (s8 (*)(void))(void (*)(void))Scene_ReadFourthTerminal,
    (s8 (*)(void))(void (*)(void))Scene_ReadFifthTerminal, (s8 (*)(void))(void (*)(void))Scene_TogglePowerSwitch,
    (s8 (*)(void))(void (*)(void))Scene_CheckFactoryExit,  (s8 (*)(void))(void (*)(void))Scene_CheckReiLock,
};

/* D_801FE4F4 */
PORT(const)
Callback g_Scenario09RunHandlers[SCENARIO_09_RUN_HANDLER_COUNT] = {
    Scene_JoinAdultNinaWithGarr, Scene_JoinGarrWithAdultNina,
    Scene_JoinAdultNinaMomo,     Scene_JoinMomo,
    Scene_JoinAdultNina,         Party_JoinPeco,
    Scene_JoinMomoPeco,          Scene_JoinPeco,
    Scene_JoinMomoWithPeco,      Scene_RebuildRyuGarrParty,
    Scene_JoinAdultNinaWithRei,  Scene_JoinReiAdultNina,
    Scene_JoinReiWithAdultNina,  Scene_JoinRyuAdult,
};

/* D_801FE52C */
PORT(const)
Callback g_Scenario09DispatchHandlers[SCENARIO_09_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei,
    Scene_RemoveReiGarr,
    Scene_RemoveGarr,
    Scene_RemoveGarrAdultNina,
    Scene_RemoveReiAdultNina,
    Scene_RemoveAdultNina,
    Scene_StashPartyExceptRyuAdult,
    Scene_RemoveMomo,
    Scene_RemovePeco,
    Scene_RemoveRyuAdult,
};
/* D_801FE554 */
u8 g_SceneCameraActorSlot ALIGNED(4) = 0x00;
