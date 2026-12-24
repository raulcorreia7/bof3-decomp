#include "engine/game/00/game_00.h"
#include "shared/etc.h"

/* The scroll to the party, the return from battle and the camera look. */
#include "hooks/mods.h"

static void Game_CameraLookEnd(void);

/* func_80197EFC */
MATCH void Game_ScrollToParty(void) {
    u16* state;

    Game_BattleScrollToLeader();
    Game_BattleRunPartyAnims();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    state = &g_GameEntrySubstate;
    (*state)++;
}

/* func_80197F48 */
MATCH void Game_ReturnFromBattle(void) {
    u8  changed;
    u8* flags;
    u8* sel;
    u32 i;

    changed = 0;
    if (g_AreaCameraMoving == 0 && EMI_IsReady() != 0) {
        g_AreaDrawMode = GFX_LAYER_FIELD_SCENE;
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        Game_BattlePlaceFieldMembers();
        flags            = &g_Battle.outcome.options;
        g_EncounterSteps = 0;
        if ((*flags & BATTLE_OPT_KEEP_SCROLL) == 0) {
            Area_ScrollAdvance(Area_HeightSample(g_AreaCamera.scroll_x.fixed, g_AreaCamera.scroll_y.fixed));
        }
        if ((*flags & BATTLE_OPT_KEEP_BGM) == 0 && (g_Battle.outcome.result & BATTLE_RESULT_NO_BGM) == 0 &&
            g_SaveData.snd_bgm_id != BGM_NONE) {
            for (i = 0; i < SND_SEQ_STATE_SIZE; i++) {
                D_80148A50[i] = D_8018E268[i];
            }
            sel = &g_SaveData.snd_bgm_id;
            SsSepReplay(g_SelectionEffectVoices[g_BGMTracks[*sel].sep_slot], g_BGMTracks[*sel].sequence);
            SND_SeqSetVolume((u16)(s8)(u8)g_SelectionEffectVoices[g_BGMTracks[*sel].sep_slot],
                             g_BGMTracks[*sel].sequence, 0, 0);
            SND_SeqFadeIn((u16)(s8)(u8)g_SelectionEffectVoices[g_BGMTracks[*sel].sep_slot], g_BGMTracks[*sel].sequence,
                          0x64, 8);
        }
        g_Battle.outcome.options = 0;
        g_Battle.encounter       = BATTLE_ENC_RANDOM;
        Area_EncounterRollThreshold(0);
        Game_UpdatePostBattleProgress();
        (void)HOOK_EVENT(HOOK_FAIRY_TICK);
        changed = 1;
    }
    Game_BattleRunPartyAnims();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    if (changed != 0) {
        g_GameMode          = GAME_MODE_FIELD;
        g_GameEntrySubstate = 0;
        g_GameRequest       = GAME_REQUEST_IDLE;
    }
}

/* func_80198170 */
MATCH void Game_CameraLookUpdate(void) {
    if (g_GameEntrySubstate == 0) {
        Game_CameraOrbitByPad();
    } else {
        Game_CameraLookEnd();
    }
    Area_RunLoadingFrame();
}

/* func_801981B4 */
MATCH static void Game_CameraLookStep(void) {
    Game_CameraOrbitByPad();
}

/* func_801981D4 */
MATCH static void Game_CameraLookEnd(void) {
    Game_EaseCameraToRest();
    if (g_AreaCameraAngle.vx == -682 && g_AreaCameraAngle.vz == ANGLE_45) {
        g_SysThreads[0].tail.game_entry.request  = GAME_REQUEST_IDLE;
        g_SysThreads[0].tail.game_entry.state    = GAME_MODE_FIELD;
        g_SysThreads[0].tail.game_entry.substate = 0;
    }
}

/* Merged from game_menus.c */
/* The update, overlay load and return of the shop, fishing, ability menu and shisu modes. */

static inline void Game_RunMapLoadHandshake(void) {
    SYS_ThreadWait(1U);
    SYS_ThreadWait(1U);
    g_EmiStreamFlags = 0x20;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1U);
    }
    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    if (WINDOW_EFFECT_BUSY()) {
        do {
            Area_RunLoadingFrame();
            SYS_ThreadWait(1U);
        } while (WINDOW_EFFECT_BUSY());
    }
    g_GameMode          = GAME_MODE_FIELD;
    g_GameEntrySubstate = 0;
    g_GameRequest       = GAME_REQUEST_IDLE;
    Area_RunFrame();
}

/* func_80198234 */
MATCH void Game_ShopUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameShopStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80198270 */
MATCH void Game_ShopLoadOverlay(void) {
    Actor* work;
    u16*   substate;

    if (g_MenuFontParam >= 0) {
        work = &g_Actors[g_MenuFontParam];
        SELF_SET(work);
        if (work->args[0] == 9) {
            g_GameMode          = GAME_MODE_FIELD;
            g_GameEntrySubstate = 0u;
            g_GameRequest       = GAME_REQUEST_IDLE;
            if (!(work->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
                work->direction = work->target_direction;
                Script_DispatchSelector(SELF(Actor)->direction);
                work->interaction_flags = (work->interaction_flags | ACTOR_INTERACTION_MOVING);
            }
            work->interaction_flags = (work->interaction_flags & ~ACTOR_INTERACTION_SCRIPT_PENDING);
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            Area_RunFrame();
            return;
        }
    }
    EMI_ArchiveLoad(EMI_SLOT_SHOP);
    while (EMI_IsReady() == 0) {
        Area_RunLoadingFrame();
        SYS_ThreadWait(1u);
    }
    GFX_PaletteCopy(1u);
    GFX_PaletteCopy(2u);
    g_GfxPalettePending = 1u;
    Area_RunFrame();
    substate = &g_GameEntrySubstate;
    *substate += 1;
}

/* func_801983D8 */
MATCH void Game_ShopReturn(void) {
    g_EmiStreamFlags = 0x20;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        Area_RunLoadingFrame();
        SYS_ThreadWait(1u);
    }
    if (g_GameRequestFlags & AREA_LOAD_FLAG_FAIRY_VILLAGE) {
        EMI_ArchiveLoad(EMI_SLOT_COMMU00);
        while (EMI_IsReady() == 0) {
            Area_RunLoadingFrame();
            SYS_ThreadWait(1u);
        }
        Fairy_RollType8Labels();
    }
    g_GameMode          = GAME_MODE_FIELD;
    g_GameEntrySubstate = 0u;
    g_GameRequest       = GAME_REQUEST_IDLE;
    Area_RunFrame();
}

/* func_801984AC */
MATCH void Game_FishingUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameFishingStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_801984E8 */
MATCH void Game_FishingEnd(void) {
    RECT rect;
    u32* fishing_sessions = &g_FishingSessions;

    *fishing_sessions = *fishing_sessions + 1;
    Fishing_SpawnFish();
    UI_ModeSet(UI_MODE_FADE_IN);
    Camera_Update();
    Area_SceneDraw();
    rect.w = 64;
    rect.x = 0;
    rect.h = 120;
    rect.y = (g_GfxBufferIndex * SCREEN_HEIGHT) + 80;
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 0x340, 0x100);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MOVE));
    Fishing_RunFrame();
    g_EncounterSteps = 0;
    g_GameRequest    = GAME_REQUEST_IDLE;
    {
        u16 substate   = g_GameEntrySubstate;
        u16 walk_flags = g_AreaWalkFlags;
        substate += 1;
        walk_flags &= 0xFFBF;
        g_Game.walk_flags   = walk_flags;
        g_GameEntrySubstate = substate;
    }
}

/* func_801985C8 */
MATCH void Game_FishingReturn(void) {
    u8 selection;

    g_EmiStreamFlags = 0x20;
    g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        Fishing_RunSceneFrame();
        SYS_ThreadWait(1);
    }
    selection = g_SaveData.snd_bgm_id;
    if (selection != GAME_NONE && g_GamePrevSelection != selection) {
        SND_StartDecrescendo(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence, BGM_CUE_LEVEL_DEFAULT,
                             16);
    }
    UI_ModeSet(UI_MODE_FADE_OUT);
    while (WINDOW_EFFECT_BUSY()) {
        Fishing_RunSceneFrame();
        SYS_ThreadWait(1);
    }
    Game_RequestAreaChange(LOHU(g_GameLastAreaId), LOWU(g_GameLastX), LOWU(g_GameLastY), FACING_DOWN_RIGHT);
    selection = g_SaveData.snd_bgm_id;
    if (selection != GAME_NONE && g_GamePrevSelection != selection) {
        SND_SeqStop(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence);
    }
    g_GameMode          = GAME_MODE_AREA_LOAD;
    g_GameEntrySubstate = 0;
}

/* func_80198744 */
MATCH void Game_AbilityMenuUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_MenuAbilityOpen;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80198780 */
MATCH void Game_AbilityMenuLoad(void) {
    u16* ent;
    u16  ev;

    GAME_START_STREAM_AND_STAGE_PALETTE(EMI_SLOT_BATE);
}

/* func_8019883C */
MATCH void Game_AbilityMenuReturn(void) {
    Game_RunMapLoadHandshake();
}

/* func_80198904 */
MATCH void Game_ShisuUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameShisuStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80198940 */
MATCH void Game_ShisuLoad(void) {
    u16* ent;
    u16  ev;

    GAME_START_STREAM_AND_STAGE_PALETTE(EMI_SLOT_SHISU);
}

/* func_801989FC */
MATCH void Game_ShisuReturn(void) {
    Game_RunMapLoadHandshake();
}

/* Merged from game_scene_camera.c */
/* The scene camera: update, run, orbit and end. */

/* func_80198AC4 */
MATCH void Game_SceneCameraUpdate(void) {
    PORT(const) Callback* entry;
    Callback              handler;

    entry   = &g_GameSceneCameraStepHandlers[g_GameEntrySubstate];
    handler = *entry;
    handler();
}

/* func_80198B00 */
MATCH void Game_RunScene(void) {
    Area_SceneDispatch();
    Game_RunSceneFrame();
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        g_GameMode = GAME_MODE_FIELD;
    }
}

/* func_80198B44 */
MATCH void Game_SceneCameraOrbit(void) {
    Game_CameraOrbitByPad();
    Game_RunSceneFrame();
}

/* func_80198B6C */
MATCH void Game_SceneCameraEnd(void) {
    Game_EaseCameraToRest();
    Game_RunSceneFrame();
    if ((g_AreaCameraAngle.vx == -0x2AA) && (g_AreaCameraAngle.vz == 512)) {
        g_GameEntrySubstate = GAME_SCENE_CAMERA_STEP_RUN;
    }
}
