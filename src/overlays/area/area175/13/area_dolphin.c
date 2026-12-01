/* area175: code that recurs in other area overlays. */
#include "area175_13.h"
#include "menu/save_data.h"

#include "shared/Area_InitSpin.h"

/* func_801F31E4 */
MATCH static void Area_DolphinFadeRun(void) {
    SYS_DISPATCH_BYTE(D_801F45EC + 0xC, SELF(Actor)->header.mode);
}

/* func_801F3228 */
MATCH static void Area_DolphinFadeStart(void) {
    Actor* work;

    SELF(Actor)->timer       = 16;
    SELF(Actor)->header.mode = 1;
    work                     = SELF(Actor);
    work->tint.bytes.rgb.b   = 0;
    work->tint.bytes.rgb.g   = 0;
    work->tint.bytes.rgb.r   = 0;
}

/* func_801F3264 */
MATCH static void Area_DolphinFadeIn(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.bytes.rgb.r += 6;
        SELF(Actor)->tint.bytes.rgb.g += 6;
        SELF(Actor)->tint.bytes.rgb.b += 6;
    } else {
        MESSAGE_START_WAIT(MSG_AREA175_ASK_REPLAY_SCENE);
        SELF(Actor)->header.mode = 2;
    }
    Area_DrawScreenTint();
}

/* func_801F3324 */
MATCH static void Area_DolphinFadeWaitMessage(void) {
    if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
}

/* func_801F3374 */
MATCH static void Area_FadeOutScreenTint(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.bytes.rgb.r -= 6;
        SELF(Actor)->tint.bytes.rgb.g -= 6;
        SELF(Actor)->tint.bytes.rgb.b -= 6;
    } else {
        SELF(Actor)->header.mode = 4;
    }
    Area_DrawScreenTint();
}

/* func_801F3418 */
MATCH static void Area_ClearActor_801F3418(void) {
    Actor_Clear();
}

#include "shared/Area_DrawScreenTint.h"

static void Area_DolphinDrawDisc(s16 x, s16 y, s16 radius);

MATCH void Area_DrawScreenTint(void) {
    Screen_DrawTintLayer(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F352C */
MATCH static void Area_RunMode_801F352C(void) {
    SYS_DISPATCH_BYTE(D_801F45EC + 0x20, SELF(Actor)->header.mode);
}

/* func_801F3570 */
MATCH static void Area_DolphinDiscStart(void) {
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
}

/* func_801F35B4 */
MATCH static void Area_DolphinDiscGrow(void) {
    Area_DolphinDrawDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->timer);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 31U) {
        SELF(Actor)->timer = 30;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F3644 */
MATCH static void Area_DolphinDiscShrink(void) {
    u8 mode;

    Area_DolphinDrawDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->timer);
    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F36BC */
MATCH static void Area_ClearActor_801F36BC(void) {
    Actor_Clear();
}

/* Draws a filled disc as a fan of 32 semi-transparent Gouraud triangles around (x, y) with the
 * given radius; the centre corner is white and the rim black. */
/* func_801F36DC */
MATCH static void Area_DolphinDrawDisc(s16 x, s16 y, s16 radius) {
    POLY_G3* packet;
    s32      angle;
    s32      next;
    s32      other;
    s32      scale;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    angle = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        next   = angle + 128;
        other  = (u16)next;
        setXY2(packet, x, y, (s16)(x + FIXED_MUL(radius, rcos((u16)angle))), (s16)(y + FIXED_MUL(radius, rsin((u16)angle))));
        packet->x2 = (s16)(x + FIXED_MUL(radius, rcos(other)));
        scale      = rsin(other);
        setRGB0(packet, 0x80, 0x80, 0x80);
        setRGB1(packet, 0, 0, 0);
        setRGB2(packet, 0, 0, 0);
        packet->y2 = (s16)(y + FIXED_MUL(radius, scale));
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

#include "overlays/area/shared/Fairy_AnswerWaitForNightfall.h"

#include "overlays/area/shared/Fairy_AnswerReplayScene.h"

#include "overlays/area/shared/FairyMusician_AnswerPlaySongs.h"

#include "overlays/area/shared/FairyCopyShop_AnswerGiveItem.h"

#include "overlays/area/shared/FairyCopyShop_AnswerConfirmItem.h"

#include "overlays/area/shared/FairyCopyShop_AnswerChooseOther.h"

#include "overlays/area/shared/FairyCasino_AnswerPlayGames.h"

#include "overlays/area/shared/FairyCasino_AnswerHighLowRulesKnown.h"

#include "overlays/area/shared/FairyCasino_AnswerHighLowRulesUnderstood.h"

#include "overlays/area/shared/FairyCasino_AnswerHighLowKeepPlaying.h"

#include "overlays/area/shared/FairyCasino_AnswerGameChoice.h"

#include "overlays/area/shared/FairyCasino_AnswerNumbersRulesNeeded.h"

#include "overlays/area/shared/FairyCasino_AnswerNumbersRulesUnderstood.h"

#include "overlays/area/shared/FairyCasino_AnswerNumbersGiveUp.h"

#include "overlays/area/shared/FairyCasino_AnswerNumbersPlayAgain.h"

#include "overlays/area/shared/FairyCasino_AnswerPickNumbersInvite.h"

#include "overlays/area/shared/FairyCasino_AnswerPickNumbersRulesRemembered.h"

#include "overlays/area/shared/FairyCasino_AnswerPickNumbersRulesUnderstood.h"

#include "overlays/area/shared/FairyCasino_AnswerPickNumbersTryAgain.h"

#include "overlays/area/shared/FairyFortuneTeller_AnswerPreviousLifeName.h"

#include "overlays/area/shared/FairyCasino_AnswerHighLowPlayAgain.h"

#include "overlays/area/shared/FairyNickname_AnswerHelpNicknames.h"

/* func_801F3D60 */

#include "overlays/area/shared/FairyNickname_AnswerWhoGivesNicknames.h"

/* func_801F3D94 */

#include "overlays/area/shared/FairyNickname_AnswerThinkNewNickname.h"

/* func_801F3DB8 */

#include "overlays/area/shared/FairyNickname_AnswerLikeNickname.h"

#include "overlays/area/shared/FairyNickname_AnswerKeepMakingNicknames.h"

#include "overlays/area/shared/Fairy_AnswerKnowsWhatToDo.h"

#include "overlays/area/shared/UI_MessageAnswerSet.h"

#include "overlays/area/shared/FairySinger_AnswerHearSong.h"

/* func_801F3F2C */
MATCH s32 Area_FairyVillageDolphinReturnFromCell(s32 entry_x, s32 entry_y) {
    u8* flag;

    if ((u32)(FIX_INT(entry_x) - 65) < 4 && (u32)(FIX_INT(entry_y) - 20) < 4) {
        flag = &D_801455C7;
        if (*flag != 0) {
            *flag = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
            Game_RequestAreaChange(g_SaveData.return_point.area_id, g_SaveData.return_point.x, g_SaveData.return_point.y, FACING_DOWN_RIGHT);
        }
    } else {
        D_801455C7 = 1;
    }
    return 0;
}

MATCH static void Area_QueueSelectEffect(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 1));
}

/* Area_PinActorToScrollX */
/* Area_PinActorToScrollX */
/* func_801F3FDC */
MATCH static void Area_PinActorToScrollX(void) {
    if (g_AreaScrollTargetX <= TO_COORD(46)) {
        SELF(Actor)->pos.x.fixed = g_AreaScrollTargetX;
    }
}

/* func_801F400C */
MATCH static void Area_FairyVillageDolphinShakeDuringMessage(void) {
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        SELF(Actor)->pos.x.fixed += D_801F5360[g_FrameCount & 0xF] << 11;
        SELF(Actor)->pos.y.fixed -= D_801F5360[g_FrameCount & 0xF] << 11;
        g_CurrentActor->unk_7E -= 2;
    } else {
        SELF(Actor)->pos.x.fixed = TO_COORD(44);
        SELF(Actor)->pos.y.fixed = TO_COORD(92);
        SELF(Actor)->work[1]     = 0;
    }
}

MATCH void func_801F40AC(void) {
    u8 slot;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    slot                          = SELF(Actor)->param.actor_slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                         = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type        = 0x1F;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.x.fixed = TO_COORD(46);
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.y.fixed = TO_COORD(92);
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.z.fixed = TO_COORD(416);
        return;
    }
    g_CurrentActor->unk_7E -= 2;
}

/* func_801F4204 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F45EC + 0xD84, SELF(Actor)->work[1]);
}

MATCH static void func_801F4248(void) {
    void** scratchpad;
    Actor* work;

    scratchpad    = SP_PTR(void*, 0u);
    work          = scratchpad[0x44u / sizeof(void*)];
    work->counter = 0x20;
    work          = g_Self;
    work->work[1] = 1;
}

MATCH static void func_801F426C(void) {
    Actor* work;
    Actor* check;

    work = SELF(Actor);
    work->counter--;
    if (work->counter != 0) {
        check = SELF(Actor);
        check->pos.x.fixed += D_801F5378[check->counter & 0xF] << 11;
        check->pos.y.fixed -= D_801F5378[check->counter & 0xF] << 11;
        g_CurrentActor->unk_7E -= 2;
    } else {
        SELF(Actor)->work[1] = 0;
    }
}

MATCH static void func_801F431C(void) {
    SpawnedActor* slot;
    s32           index;

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x39;
        slot->screen_x     = SELF(Actor)->screen_x;
        slot->screen_y     = SELF(Actor)->screen_y;
    }
}

MATCH static void func_801F439C(void) {
    u8* bank;
    u8* table;
    u8* row;

    bank  = g_AreaLoads[g_GameAreaId];
    table = FIELD(u8*, bank, 0x10);
    row   = FIELD(u8*, table, g_ScriptState->script_index * 4);
    row += g_ScriptState->cursor;
    MESSAGE_START_WAIT(D_801F5388[row[2]]);
    g_ScriptState->flags &= ~0x10;
    g_ScriptState->flags |= 0x20;
    g_ScriptState->cursor++;
}

MATCH static void func_801F446C(void) {
    g_ScriptState->flags |= 0x40;
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
    Script_Select(0xAU);
}

/* Area_FairyVillageDisarmReturn */
/* func_801F44D8 */
MATCH static void Area_FairyVillageDisarmReturn(void) {
    if (g_ScenarioState.scenario_id >= 8) {
        func_801EECA4();
    }
    D_801455C7 = 0;
    if (g_GameCellType != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
    }
}

/* Area_FairyVillageCheckEventCell */
/* func_801F4528 */
MATCH s32 Area_FairyVillageCheckEventCell(u16 handler_x, u16 handler_y) {
    if (handler_x == 0x3F && handler_y == 0xE && g_Game.members[0].facing == FACING_UP) {
        if (g_ScenarioState.scenario_id >= 8) {
            g_SceneEventState.mode = 0x1A;
        } else {
            g_SceneEventState.mode = SCENE_EVENT_MESSAGE;
        }
        return 1;
    }
    return 0;
}

MATCH static void func_801F4594(Actor* actor) {
    actor->header.mode = 4;
    actor->unk_78      = 2;
    actor->unk_77      = 0xD;
    actor->unk_7E      = 0;
    SYS_SetFlag(g_SceneEventFlags, 149);
    Scene_SetupParty(4);
    g_ScriptVars[0] = 0;
}
