/* area096: one source file; the bytes show no boundary inside this image. */
#include "area096_13.h"

static void Area_FloorTilesDraw(s32 depth, s32 height);

/* area096's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C48 */
MATCH void Area_FloorTilesStart(void) {
    u8* width;

    if (SYS_TestFlag(g_SceneEventFlags, 32) != 0) {
        g_AreaSceneMode = 1;
        Actor_Clear();
    } else {
        width                               = &AREA_MAP_BUNDLE->width;
        g_AreaCellCodes[*width * 60 + 0x45] = 0x10;
        g_AreaCellCodes[*width * 60 + 0x46] = 0x10;
        Area_FloorTilesDraw(-0x100, 0x80);
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2D04 */
MATCH void Area_FloorTilesWait(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 32) != 0) {
        g_AreaSceneMode          = 1;
        SELF(Actor)->pos.z.fixed = -0x100;
        SELF(Actor)->param.value = 0x80;
        SELF(Actor)->timer       = 10;
        SELF(Actor)->header.step++;
        Area_FloorTilesDraw(-0x100, 0x80);
    }
}

#include "overlays/area/shared/Area_FloorTilesCountdown.h"

#include "overlays/area/shared/Area_DepthSweepStep.h"

/* Area_SweepDepthStep */
/* Area_SweepDepthStep */
/* func_801F2E50 */
MATCH void Area_SweepDepthStep(void) {
    AREA_DEPTH_SWEEP_STEP(Area_FloorTilesDraw);
}

#include "overlays/area/shared/Area_FloorTilesDraw.h"

#include "overlays/area/shared/Area_RewindCursorForSpawnedActorBody.h"

MATCH static void func_801F3078(void) {
    AREA_REWIND_CURSOR_FOR_SPAWNED_ACTOR_BODY();
}

MATCH static void func_801F3188(void) {
    u8 index;

    index = Actor_FindFreeSpawned();
    if (index != 0xFF) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x37;
        g_SpawnedActors[index].pos.x.fixed  = 0x410000;
        g_SpawnedActors[index].pos.y.fixed  = 0x3C8000;
        g_SpawnedActors[index].pos.z.fixed  = TO_COORD(512);
        g_SpawnedActors[index].unk_2C       = 0x58;
        g_SpawnedActors[index].unk_07       = 0x12;
        g_SpawnedActors[index].layer        = 1;
        g_SpawnedActors[index].unk_06       = 0;
        g_SpawnedActors[index].unk_29       = 6;

        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));

        if (g_GameAreaId == AREA_ID_BEFORE_MOUNT_GLAUS_BEFORE_NUE) {
            SYS_SetFlag(g_SceneEventFlags, 0x20);
        } else if (g_ScenarioState.scenario_id < 7) {
            SYS_SetFlag(g_SceneEventFlags, 0x21);
        } else {
            SYS_SetFlag(g_SceneEventFlags, 0x22);
        }
    } else {
        g_CurrentActor->unk_7E -= 2;
    }
}

#include "overlays/area/shared/Area_StepToGround.h"

MATCH static void func_801F32FC(void) {
    Actor* work;
    s32    steps;
    s32    x;
    s32    y;
    s16    ground;
    s32    floor_height;

    AREA_STEP_TO_GROUND();
}

#include "overlays/area/shared/Area_StartDirectionalScript.h"

#include "overlays/area/shared/Area_TurnAtCell.h"

#include "overlays/area/shared/Area_ToggleCellCode.h"

#include "overlays/area/shared/Area_FlipStoredActorFacingX.h"

#include "overlays/area/shared/Area_UpdateCameraHeight.h"

Callback g_AreaStepHandlers[4] = {Area_FloorTilesStart, Area_FloorTilesWait, Area_FloorTilesCountdown, Area_SweepDepthStep};
