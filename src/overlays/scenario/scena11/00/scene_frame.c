/* scena11: scene modes. */
#include "scena11_00.h"
#include "menu/save_data.h"

/* func_801F70BC */
MATCH static void Scene_BoatSwayUpdate(void) {
    Actor* entity PORT(= SELF(Actor));

    g_SceneEntityTypeHandlers[SafeIndex(entity->header.mode, SCENA11_ENTITY_TYPE_HANDLERS_COUNT, 0)]();
    g_AreaCameraRefreshCount = 2;
}

/* func_801F7104 */
MATCH static void Scene_BoatSwayInit(void) {
    s32 mode;

    g_CameraOrbitStep.x      = 0;
    g_CameraOrbitStep.y      = 0;
    g_CameraOrbitStep.z      = 0;
    g_CameraOrbitOrigin.x    = TO_COORD(g_AreaCameraAngle.vx);
    g_CameraOrbitOrigin.y    = TO_COORD(g_AreaCameraAngle.vy);
    g_CameraOrbitOrigin.z    = TO_COORD(g_AreaCameraAngle.vz);
    g_AreaCameraRefreshCount = SELF(Actor)->timer;
    mode                     = 1;
    SELF(Actor)->header.mode = mode;
}

/* func_801F7178 */
MATCH static void Scene_BoatSwayRight(void) {
    u16 angle;
    s16 scroll;

    angle                = (u16)g_AreaCameraAngle.vy;
    scroll               = angle + 244;
    g_AreaCameraAngle.vy = angle + 4;
    Area_ScrollAdvance(scroll);
    if (g_AreaCameraAngle.vy >= 241) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        }
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F7200 */
MATCH static void Scene_BoatSwayLeft(void) {
    u16 angle;
    s16 scroll;

    angle                = (u16)g_AreaCameraAngle.vy;
    scroll               = angle + 236;
    g_AreaCameraAngle.vy = angle - 4;
    Area_ScrollAdvance(scroll);
    if (g_AreaCameraAngle.vy < -240) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        }
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F7288 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F72C4 */
MATCH void Scene_ModeStart(void) {
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    g_ScenarioMode  = 1;
}

/* func_801F72E4 */
MATCH void Scene_ModeEnterArea(void) {
    u8*           sub;
    u8            index;
    SpawnedActor* record;

    if (g_GameArea.area_id == AREA_ID_LEGENDARY_MARINER_HUT) {
        sub = &g_ScriptVars[2];
        switch (*sub) {
            case 0:
                if (SYS_TestFlag(g_SceneFlags, 12) == 0) {
                    break;
                }
                if (SYS_TestFlag(g_SceneFlags, 14) != 0) {
                    break;
                }
                Game_SetScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                *sub                     = 0;
                g_ScriptVars[3]          = 0;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 8;
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 7:
                        Game_ScenarioDispatch(1);
                        Game_ScenarioDispatch(0);
                        Scene_RunScenario(0);
                        break;
                    case 8:
                        Game_ScenarioDispatch(1);
                        Scene_RunScenario(1);
                        break;
                    case 9:
                        Game_ScenarioDispatch(1);
                        Game_ScenarioDispatch(2);
                        Scene_RunScenario(0);
                        break;
                    case 10:
                        Game_ScenarioDispatch(1);
                        Scene_RunScenario(2);
                        break;
                    case 13:
                        Game_ScenarioDispatch(0);
                        Scene_RunScenario(1);
                        break;
                    case 14:
                        Game_ScenarioDispatch(0);
                        Game_ScenarioDispatch(2);
                        Scene_RunScenario(0);
                        break;
                    case 15:
                        Game_ScenarioDispatch(0);
                        Scene_RunScenario(2);
                        break;
                    case 16:
                        Game_ScenarioDispatch(2);
                        Scene_RunScenario(1);
                        break;
                    case 18:
                        Game_ScenarioDispatch(2);
                        Scene_RunScenario(2);
                        break;
                        SAFETY_DEFAULT_STMT(Game_ScenarioDispatch(1); Game_ScenarioDispatch(0); Scene_RunScenario(0))
                }
                break;
            case 1:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 2:
                g_AreaDrawFlags = 0;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_STEEL_BEACH_MAP) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_PARCH) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_ZIG_BOAT) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                Area_ScrollAdvance(0x498);
                g_AreaCameraRefreshCount = 2;
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                g_GameFlags |= 0x16;
                break;
            case 3:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BOAT_FROM_JUNK_TOWN) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0;
                g_GameFlags |= 0x16;
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_BOOST_COUNTER) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                Game_ScenarioDispatch(3);
                break;
            case 2:
                Area_ScrollAdvance(0x200);
                g_AreaCameraRefreshCount = 2;
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                break;
            case 9:
                break;
            case 10:
                index = Actor_FindFreeSpawned();
                if (index == 0xFF) {
                    break;
                }
                record               = g_SpawnedActors + index;
                record->header.flags = ACTOR_FLAG_IN_USE;
                record->type         = 0x77;
                record->header.mode  = 1;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_WYNDIA_WORLD_MAP || g_GameArea.area_id == AREA_ID_MOMO_TOWER_WORLD_MAP ||
        g_GameArea.area_id == AREA_ID_RHAPALA_WORLD_MAP || g_GameArea.area_id == AREA_ID_YRAAL_WORLD_MAP ||
        g_GameArea.area_id == AREA_ID_DAUNA_WORLD_MAP) {
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0;
    }
    g_ScenarioState.mode = 2;
}

/* Deck and sea events select the actor callbacks immediately after the ten voyage steps on PS1.
 * Keep those entry points callable without relying on adjacent tables on the host. */
PORT_HELPER static inline int Scene_RunVoyageAlias(s8 step) {
    if (step == 11) {
        Scene_BeginBoatArrival();
    } else if (step == 14) {
        Scene_CheckShisuItems();
    } else {
        return 0;
    }
    return 1;
}

/* func_801F7748 */
MATCH void Scene_ModeRun(void) {
    PORT(if (Scene_RunVoyageAlias(g_ScenarioState.step)) return;)
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F7784 */
MATCH void Scene_ModeIdle(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C60[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FAEC0 */
PORT(const)
Callback g_SceneEntityTypeHandlers[SCENA11_ENTITY_TYPE_HANDLERS_COUNT] = {Scene_BoatSwayInit, Scene_BoatSwayRight,
                                                                          Scene_BoatSwayLeft};

/* D_801FAECC */
u8 g_SceneTreeDropModes[SCENA11_TREE_DROP_MODES_COUNT] = {0x00, 0x00, 0x02, 0x02, 0x02, 0x04, 0x04, 0x04,
                                                          0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05};

/* D_801FAEDC */
ScenarioHandlers g_Scenario11Handlers = {
    Scene_RunFrame,
    Scene_DispatchActor,
    Scene_CheckNever,
    Scene_Scenario11TestArriveTrigger,
    Scene_Scenario11TestCellTrigger,
};

/* D_801FAEF0 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
/* D_801FAEFC */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle, Scene_RunBoatVoyage, Scene_RunBoatArrival, Scene_ShisuIngredientsRun, Scene_IngredientHuntRun,
    Scene_CafeRun,  Scene_RunParchShisu, Scene_ModeIdleSlot7,  Scene_RunMarinerVoyage,    Scene_RunVoyageEnd};

/* D_801FAF24 */
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot0);
SCENE_ACTOR_THUNK_0(Scene_BeginBoatArrival);
SCENE_ACTOR_THUNK_0(Scene_ShisuIngredientsBegin);
SCENE_ACTOR_THUNK_0(Scene_CafeBegin);
SCENE_ACTOR_THUNK_0(Scene_CheckShisuItems);
SCENE_ACTOR_THUNK_0(Scene_BeginParchShisu);
SCENE_ACTOR_THUNK_0(Scene_BeginIdleWait);
SCENE_ACTOR_THUNK_0(Scene_BeginVoyageTalk);
SCENE_ACTOR_THUNK_0(Scene_BeginVoyageEnd);
SCENE_ACTOR_THUNK_0(Scene_StartHarborEvent);
SCENE_ACTOR_THUNK_0(Scene_StartDeckEvent);
SCENE_ACTOR_THUNK_0(Scene_ResetDeckEvent);
SCENE_ACTOR_THUNK_0(Scene_StartSeaEvent);
SCENE_ACTOR_THUNK_0(Scene_ResumeSeaEvent);
SCENE_ACTOR_THUNK_0(Scene_RetryCafeGame);

SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot0),        SCENE_ACTOR_BIND(Scene_BeginBoatArrival),
    SCENE_ACTOR_BIND(Scene_ShisuIngredientsBegin), SCENE_ACTOR_BIND(Scene_CafeBegin),
    SCENE_ACTOR_BIND(Scene_CheckShisuItems),       SCENE_ACTOR_BIND(Scene_BeginParchShisu),
    SCENE_ACTOR_BIND(Scene_BeginIdleWait),         SCENE_ACTOR_BIND(Scene_BeginVoyageTalk),
    SCENE_ACTOR_BIND(Scene_BeginVoyageEnd),        SCENE_ACTOR_BIND(Scene_StartHarborEvent),
    SCENE_ACTOR_BIND(Scene_StartDeckEvent),        SCENE_ACTOR_BIND(Scene_ResetDeckEvent),
    SCENE_ACTOR_BIND(Scene_StartSeaEvent),         SCENE_ACTOR_BIND(Scene_ResumeSeaEvent),
    SCENE_ACTOR_BIND(Scene_RetryCafeGame)};

/* D_801FAF60 */
PORT(const)
Callback g_Scenario11RunHandlers[SCENARIO_11_RUN_HANDLER_COUNT] = {
    Scene_JoinAdultNinaMomo,      Scene_JoinAdultNina,    Scene_JoinMomo,
    Scene_JoinAdultNinaMomoSlot3, Scene_JoinMomoWithGarr, Scene_JoinMomoSlot5,
    Scene_JoinMomoPeco,           Scene_JoinPeco,         Scene_JoinReiGarr,
};

/* D_801FAF84 */
PORT(const)
Callback g_Scenario11DispatchHandlers[SCENARIO_11_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei, Scene_RemoveGarr, Scene_RemovePeco, Scene_RemoveMomo, Scene_RemoveAdultNina,
};
