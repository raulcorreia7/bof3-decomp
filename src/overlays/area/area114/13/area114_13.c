/* area114: one source file; the bytes show no boundary inside this image. */
#include "area114_13.h"

static s32 func_801F2E48(void);

/* func_801F2C68 */
MATCH static s32 Area_StartGeneFoundEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = SCENE_EVENT_GENE_FOUND;
    g_SceneEventState.step      = 0;
    g_SceneEventState.selection = 13;
    return 0;
}

MATCH s32 func_801F2CA8(Actor* work) {
    Game_SetScriptActive();
    g_SceneEventState.mode = 62;
    g_SceneEventState.step = 0;
    work->unk_7C           = 5;
    return 0;
}

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
MATCH void func_801F2CF0(void) {
    switch (g_SceneEventStep) {
        case 0:
            g_SceneEventStep = func_801F2E48();
            break;
        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventMode = SCENE_EVENT_NONE;
                g_SceneEventStep = 0;
            }
            break;
        case 5:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                Game_ClearScriptActive();
                g_SceneEventMode = SCENE_EVENT_NONE;
                g_SceneEventStep = 0;
            }
            break;
        case 10:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                SND_BGMPause(g_SndBGMId);
                SND_XAStartStream(2, 1);
                g_SceneEventStep = 0xB;
            }
            break;
        case 11:
            if (SND_XAIsIdle() & BYTE_MASK) {
                if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                    SND_BGMResume(g_SndBGMId);
                    Game_ClearScriptActive();
                    g_ScriptWorkRecord->unk_7C = 9;
                    g_SceneEventMode           = SCENE_EVENT_NONE;
                    g_SceneEventStep           = 0;
                }
            }
            break;
    }
}

MATCH static s32 func_801F2E48(void) {
    s32 message;
    s32 result;

    switch (D_801454EC) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            message = 1;
            goto set_result_1;

        case 10: {
            u8* flags = g_SceneEventFlags;

            if (SYS_TestFlag(flags, 0x96) != 0) {
                goto set_msg5_result1;
            }
            Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG, 3, 0);
            SYS_SetFlag(flags, 0x96);
            message = 2;
            result  = 5;
            break;
        }

        case 11: {
            u8* flags = g_SceneEventFlags;

            if (SYS_TestFlag(flags, 0x97) != 0) {
                message = 5;
                goto set_result_1;
            }
            Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_MASTERS_ROD, 1, 0);
            SYS_SetFlag(flags, 0x97);
            message = 6;
            result  = 5;
            if (SYS_TestFlag(flags, 0x96) == 0) {
                Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG, 3, 0);
                SYS_SetFlag(flags, 0x96);
                message = 3;
            }
            break;
        }

        case 12:
            if (Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN) != 0) {
                message = 5;
                goto set_result_1;
            }
            Item_VitalAdd(VITAL_ITEM_FOUNTAIN_PEN);
            message = 8;
            {
                u8* flags = g_SceneEventFlags;

                if (SYS_TestFlag(flags, 0x97) == 0) {
                    Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_MASTERS_ROD, 1, 0);
                    SYS_SetFlag(flags, 0x97);
                    message = 7;
                    if (SYS_TestFlag(flags, 0x96) == 0) {
                        Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG, 3, 0);
                        SYS_SetFlag(flags, 0x96);
                        message = 4;
                    }
                }
            }
            result = 10;
            break;
    }

    goto tail;

set_msg5_result1:
    message = 5;
set_result_1:
    result = 1;

tail:
    UI_MessageStartArea(message);
    g_GameStateIndex = GAME_REQUEST_MESSAGE;
    return result;
}
