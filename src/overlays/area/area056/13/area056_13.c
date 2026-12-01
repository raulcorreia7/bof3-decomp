/* area056: one source file; the bytes show no boundary inside this image. */
#include "area056_13.h"

/* func_801F2C04 */
MATCH static s32 Area_ChoiceSetFlag8(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, 8);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* Twin of Area_ChoiceSetFlag8 in this image (scene flag 9 instead of 8);
 * consolidate the bodies in the polish pass. */
/* func_801F2CAC */
MATCH static void Area_ChoiceSetFlag9(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, 9);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* Twin of Area_ChoiceSetFlag8 in this image (scene flag 10 instead of 8);
 * consolidate the bodies in the polish pass. */
/* func_801F2D54 */
MATCH static void Area_ChoiceSetFlag10(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, 10);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* The Area_ChoiceSetFlag8 request entry with the palette and flag guards
 * swapped (scene flag 11). */
MATCH static void func_801F2DFC(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 0) {
        SYS_SetFlag(D_80144EA0, 11);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* Twin of Area_ChoiceSetFlag8 in this image (scene flag 12 instead of 8);
 * consolidate the bodies in the polish pass. */
/* func_801F2EA8 */
MATCH static void Area_ChoiceSetFlag12(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, 12);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* The Area_ChoiceSetFlag8 request entry with the palette and flag guards
 * swapped (scene flag 13). */
MATCH static void func_801F2F50(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 0) {
        SYS_SetFlag(D_80144EA0, 13);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* Twin of Area_ChoiceSetFlag8 in this image (scene flag 14 instead of 8);
 * consolidate the bodies in the polish pass. */
/* func_801F2FFC */
MATCH static void Area_ChoiceSetFlag14(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0] = 2;
        D_80145E92[0] = 7;
        D_80145E93[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, 14);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* func_801F30A4 */
MATCH static void Area_AnswerSelectMessage(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 9);
}

/* func_801F30CC */
MATCH static void Area_AnswerSelectMessage_801F30CC(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0xA);
}

/* func_801F30F4 */
MATCH static void Area_AnswerSelectMessage_801F30F4(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0xB);
}

/* func_801F311C */
MATCH static void Area_AnswerSelectMessage_801F311C(void) {
    WORLD_SELECT_ANSWER_MESSAGE_ON_VALUE(2, 0xC);
}

/* func_801F3144 */
MATCH static void Area_AnswerSelectMessage_801F3144(void) {
    WORLD_SELECT_ANSWER_MESSAGE_ON_VALUE(1, 0xD);
}

/* func_801F316C */
MATCH static void Area_AnswerSelectMessage_801F316C(void) {
    WORLD_SELECT_ANSWER_MESSAGE_ON_VALUE(1, 0xE);
}

MATCH void func_801F3194(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        *D_80145E91 = 2;
        *D_80145E92 = 7;
        *D_80145E93 = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
}

/* The cell's palette step: clears the pending message, plays the change sound, and applies the
 * cell palette once the counter byte has run to 0x7F. */
MATCH static void func_801F3200(void) {
    u8* type;

    MESSAGE_REQUEST_CLEAR();
    type = D_80145E92;
    if (g_UIMessageChoice != 0) {
        return;
    }

    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
    if ((D_80144EA1 & 0x7F) != 0x7F) {
        return;
    }

    D_80145E91[0] = 2;
    *type         = 7;
    D_80145E93[0] = 0;
    Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
}

/* func_801F3284 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[1]);
}

MATCH static void func_801F32C8(void) {
    Actor* actor;
    s16    height;

    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    height                  = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    actor                   = SELF(Actor);
    COORD_INT(actor->pos.z) = height + 0x7D0;
    actor->work[1]          = 1;
    actor->vel.x            = 0;
    actor->vel.y            = 0;
    actor->vel.z            = 0;
    actor->gravity          = -8;
    g_GameState->u.field.unk_122 -= 2;
}

MATCH static void func_801F3354(void) {
    s16 height;
    s16 landing_height;

    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    height         = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    landing_height = height;
    FAKE_HIDE_VALUE(height); /* FAKE: keeps the compare's sign extension on the call result in v0. */
    if (COORD_INT(SELF(Actor)->pos.z) < height) {
        COORD_INT(SELF(Actor)->pos.z) = landing_height;
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        SELF(Actor)->work[1]          = 2;
    }
    if ((SELF(Actor)->work[2] == 0) && (((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE)) == 0)) {
        Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
    }
    g_Game.current->u.field.unk_122 -= 2;
}

MATCH void func_801F3440(void) {
    g_AreaWalkFlags &= 0xFDFF;
    SELF(Actor)->work[1] = 0;
}

/* func_801F3464 */
MATCH static void Area_DoNothing(void) {
}

/* func_801F346C */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SceneEventFlags, 110);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SceneEventFlags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SceneEventFlags, 113);
    return 0;
}
