/* scena05: scene modes. */
#include "scena05_00.h"
#include "area/map.h"

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/scenario/shared/Scene_DispatchEntity.h"

MATCH void func_801F743C(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->vel.x       = 0;
    actor->header.mode = actor->header.mode + 1;
}

/* Hint: a3 is lhu of the low half of vx (0x0C), while 0x0C is also read as a word; the same field needs two widths. */
MATCH void func_801F745C(void) {
    Actor* work;

    work = SELF(Actor);
    func_801F7660(work->pos.x.fixed, work->pos.y.fixed, work->pos.z.fixed, work->vel.x);
    SELF(Actor)->vel.x += 16;
    if (SELF(Actor)->vel.x > 1280) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F74CC */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F74EC */
MATCH void Scene_RunActorMode(void) {
    SYS_DISPATCH_TASK(g_SceneActorModeRoutines, 1, g_Self);
}

MATCH void func_801F7530(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->vel.x       = 4096;
    actor->header.mode = actor->header.mode + 1;
}

MATCH void func_801F7554(void) {
    SpawnedActor* spawned;
    Actor*        actor;
    u8            slot;

    if ((SELF(Actor)->vel.x & 0xF) == 0) {
        slot = Actor_FindFreeSpawned();
        if (slot != GAME_NONE) {
            spawned               = &g_SpawnedActors[slot];
            spawned->header.flags = 1;
            spawned->type         = 0x26;
            actor                 = SELF(Actor);
            spawned->pos.x.fixed  = actor->pos.x.fixed;
            spawned->pos.y.fixed  = actor->pos.y.fixed;
            spawned->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed));
        }
    }
    actor = SELF(Actor);
    actor->vel.x -= 1;
    if (actor->vel.x == 0) {
        actor->header.mode += 1;
    }
}

/* func_801F7640 */
MATCH void Scene_ClearActor_801F7640(void) {
    Actor_Clear();
}

/* scales a unit-circle term to the ring radius */
static inline s32 Scene_RingRadius(s32 unit) {
    return unit * 3;
}

/* draws a ring of 16 shaded quads about (x, y, z), its rim and inner edge set by angle */
MATCH void func_801F7660(s32 x, s32 y, s32 z, u16 angle) {
    u16      radial;
    u16      next_radial;
    u8       segment;
    s32      point[3];
    MATRIX   matrix;
    s16      step;
    s16      inner_step;
    u32      difference;
    u16      step_limit;
    u16      inner_angle;
    u16      outer_angle;
    u32      step_low;
    u32      inner_color;
    u32      outer_color;
    POLY_G4* primitive;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, GetTPage(0, 1, 0x3C0, 0) & 0xFFFF);
    Camera_SetMatrix(&matrix);

    outer_color = 0x80;
    step_limit  = angle;
    step_low    = step_limit & 0xFFFF;
    if (step_low > 0x400) {
        difference  = 0x500 - step_low;
        outer_color = (difference + (difference >> 31)) >> 1;
        step_limit  = 0x400;
    }
    step        = angle - 0x100;
    inner_step  = step;
    inner_color = 0;
    if (step < 0) {
        inner_color = (u32)(-step + ((u32)-step >> 31)) >> 1;
        inner_step  = 0;
    }
    outer_angle = step_limit & 0xFFFF;
    inner_angle = inner_step & 0xFFFF;
    radial      = 0;
    next_radial = 0x100;
    segment     = 0;
    do {
        primitive = (POLY_G4*)g_GfxPrimCursor;
        SetPolyG4(primitive);
        SetSemiTrans(primitive, 1);

        point[0] = x + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rcos(radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rsin(radial))) * 16);
        point[2] = z + (rcos(outer_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&primitive->x0);
        setRGB0(primitive, outer_color, outer_color, outer_color);

        point[0] = x + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rcos(radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rsin(radial))) * 16);
        point[2] = z + (rcos(inner_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&primitive->x1);
        setRGB1(primitive, inner_color, inner_color, inner_color);

        point[0] = x + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rcos(next_radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rsin(next_radial))) * 16);
        point[2] = z + (rcos(outer_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&primitive->x2);
        setRGB2(primitive, outer_color, outer_color, outer_color);

        point[0] = x + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rcos(next_radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rsin(next_radial))) * 16);
        radial += 0x100;
        next_radial += 0x100;
        segment++;
        point[2] = z + (rcos(inner_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&primitive->x3);
        setRGB3(primitive, inner_color, inner_color, inner_color);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    } while (segment < 16);
}

/* func_801F7A78 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameRoutines, D_80146872);
}

MATCH void func_801F7AB4(void) {
    D_80146872 = 1;
}

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F7AC8 */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameAreaId == AREA_ID_WYNDIA_WORLD_MAP) {
        if (SYS_TestFlag(g_SceneFlags, 0x32)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x3E)) {
                SYS_SetFlag(g_SceneFlags, 0x3E);
                Scene_RequestChapterAdvance();
            }
        }
    }
    if (g_GameAreaId == AREA_ID_PLANT) {
        if (SYS_TestFlag(g_SceneFlags, 9) && !SYS_TestFlag(g_SceneFlags, 0xA)) {
            g_ScenarioState.state_04 = 6;
            g_ScenarioState.step     = 0;
            SCRIPT_VARS_CLEAR_ALL();
            switch (g_EmiLoadedCharacterIndex & 0x7F) {
                case 2:
                    func_801C1E3C(3);
                    func_801C1DF0(5);
                    Scene_SetupParty(4);
                    break;
                case 6:
                    func_801C1E3C(3);
                    func_801C1DF0(6);
                    Scene_SetupParty(4);
                    break;
                case 1:
                    Scene_SetupParty(4);
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_DUMP) {
        if (!SYS_TestFlag(g_SceneFlags, 9)) {
            switch (g_ScriptVars[2]) {
                case 0:
                    break;
                case 1:
                    if (!SYS_TestFlag(g_SceneFlags, 3)) {
                        g_ScriptVars[0] = 0;
                    }
                    break;
                case 2:
                    break;
                case 3:
                    func_801C1E3C(0);
                    SCRIPT_VARS_CLEAR_ALL();
                    break;
                case 4:
                    g_ScriptVars[0] = 0;
                    SYS_ClearFlag(g_SceneEventFlags, 0x26);
                    break;
                case 5:
                    g_AreaDrawFlags = 0x1F;
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_MOMO_TOWER_WORLD_MAP) {
        if (!SYS_TestFlag(g_SceneFlags, 0xC)) {
            g_ScenarioState.state_04 = 0;
            g_ScenarioState.step     = 0;
            SCRIPT_VARS_CLEAR_ALL();
        } else if (!SYS_TestFlag(g_SceneFlags, 0xD)) {
            g_ScenarioState.state_04 = 9;
            g_ScenarioState.step     = 0;
            SCRIPT_VARS_CLEAR_ALL();
        }
    }
    if (g_GameAreaId == AREA_ID_CAFE) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 1)) {
                    g_ScenarioState.state_04 = 1;
                    g_ScenarioState.step     = 2;
                }
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_EYGNOCK_ROAD) {
        if (g_ScriptVars[2] == 0) {
            if (!SYS_TestFlag(g_SceneFlags, 0x10)) {
                SND_BGMRequest(1);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                SCRIPT_VARS_CLEAR_ALL();
                g_ScenarioState.state_04 = 9;
                g_ScenarioState.step     = 0;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_CONTEST_OUTER) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 0x18)) {
                    SND_BGMRequest(0x4A);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SND_BGMPlay(0x4B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                    g_ScenarioState.state_04 = 0xA;
                    g_ScenarioState.step     = 0;
                    SCRIPT_VARS_CLEAR_ALL();
                    g_Characters[CHAR_ID_PECO].party_flags &= 0xFE;
                    g_Characters[CHAR_ID_MOMO].party_flags |= PARTY_FLAG_JOINED;
                }
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
                    g_ScenarioState.state_04 = 0xA;
                    g_ScenarioState.step     = 4;
                    SCRIPT_VARS_CLEAR_ALL();
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0x18)) {
                    SND_BGMRequest(0x4A);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SND_BGMPlay(0x4B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                    g_ScenarioState.state_04 = 0xA;
                    g_ScenarioState.step     = 0;
                    SCRIPT_VARS_CLEAR_ALL();
                    func_801C1DF0(5);
                    Scene_SetupParty(0);
                }
                break;
            case 3:
                if (!SYS_TestFlag(g_SceneFlags, 0x18)) {
                    SND_BGMRequest(0x4A);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SND_BGMPlay(0x4B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                    g_ScenarioState.state_04 = 0xA;
                    g_ScenarioState.step     = 0;
                    SCRIPT_VARS_CLEAR_ALL();
                    func_801C1DF0(6);
                    Scene_SetupParty(0);
                }
                break;
            case 4:
                if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
                    func_801C1E3C(2);
                    g_ScenarioState.state_04 = 0xA;
                    g_ScenarioState.step     = 4;
                    SCRIPT_VARS_CLEAR_ALL();
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                    func_801C1DF0(7);
                    g_Characters[CHAR_ID_MOMO].party_flags &= 0xFE;
                    g_Characters[CHAR_ID_PECO].party_flags |= PARTY_FLAG_JOINED;
                    Scene_SetupParty(4);
                }
                break;
            case 5:
                func_801C1E3C(2);
                g_ScenarioState.state_04 = 0xD;
                g_ScenarioState.step     = 6;
                SCRIPT_VARS_CLEAR_ALL();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                func_801C1DF0(7);
                g_Characters[CHAR_ID_MOMO].party_flags &= 0xFE;
                g_Characters[CHAR_ID_PECO].party_flags |= PARTY_FLAG_JOINED;
                Scene_SetupParty(0xF);
                break;
            case 6:
                func_801C1E3C(3);
                g_ScenarioState.state_04 = 0xD;
                g_ScenarioState.step     = 6;
                SCRIPT_VARS_CLEAR_ALL();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                func_801C1DF0(5);
                g_Characters[CHAR_ID_PECO].party_flags &= 0xFE;
                g_Characters[CHAR_ID_MOMO].party_flags |= PARTY_FLAG_JOINED;
                Scene_SetupParty(0x10);
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_CONTEST_FIRST_FIGHT) {
        u8* script_phase = &g_ScriptVars[2];

        if (*script_phase == 0) {
            if (!SYS_TestFlag(g_SceneFlags, 0x1D)) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_CONTEST_GARR_FIGHT) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x2F)) {
                    SND_BGMRequest(0x66);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                }
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_CONTEST_EMITAI_FIGHT) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 1:
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
                break;
            case 2:
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
                func_801BFE34(TO_COORD(0xC9), TO_COORD(0xE), 0x15);
                break;
        }
    }
    g_ScenarioState.mode_02 = 2;
}

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F83EC */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateRoutines, g_ScenarioState.state_04);
}

/* func_801F8428 */
MATCH void Scene_ModeIdle(void) {
}

MATCH void func_801F8430(void) {
    u8* step;

    step = &g_ScenarioState.step;
    switch (*step) {
        case 0:
            MESSAGE_START_WAIT(MSG_SCENA05_005);
            *step = 1;
            break;
        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2] = 1;
                *step           = 2;
                SYS_SetFlag(g_SceneFlags, 0);
                func_8019FA28(0x44, 0x1D0000, 0x1E0000, 0x80);
            }
            break;
        case 2:
            if (*g_ScriptVars == 0x2D) {
                SYS_SetFlag(g_SceneFlags, 1);
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                *step                    = 0;
                g_ScenarioState.state_04 = 0;
            }
            break;
    }
}

/* func_801F8554 */
MATCH void Scene_ModeIdle_801F8554(void) {
}

/* func_801F855C */
MATCH void Scene_ModeIdle_801F855C(void) {
}
