/* area185: one source file; the bytes show no boundary inside this image. */
#include "area185_13.h"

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

#include "overlays/area/shared/FairyNickname_AnswerWhoGivesNicknames.h"

#include "overlays/area/shared/FairyNickname_AnswerThinkNewNickname.h"

#include "overlays/area/shared/FairyNickname_AnswerLikeNickname.h"

#include "overlays/area/shared/FairyNickname_AnswerKeepMakingNicknames.h"

#include "overlays/area/shared/Fairy_AnswerKnowsWhatToDo.h"

#include "overlays/area/shared/UI_MessageAnswerSet.h"

#include "overlays/area/shared/FairySinger_AnswerHearSong.h"

#include "overlays/area/shared/Area_FairyVillageDisarmReturn.h"

/* func_801F3328 */
MATCH static void Area_QueueSelectEffect(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 1));
}

#include "overlays/area/shared/Area_PinActorToScrollX.h"

#include "overlays/area/shared/Area_FairyVillageCheckEventCell.h"

#include "overlays/area/shared/Area_FairyVillageDolphinReturnFromCell.h"

MATCH void func_801F3474(void) {
    TILE_1* tile;
    s32     i;
    s32     j;
    s32     mode;
    s32     value;
    s32     angle;
    s32     p;
    s32     flag;

    D_1F800034[0] = -0x3100;
    D_1F800034[1] = -0x3A00;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, mode, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));

    for (i = 0; i < 32; i++) {
        for (j = 0; j < 8; j++) {
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            value = (0x17F - ((i << 3) + (g_FrameCount & 0x7))) >> 1;
            setRGB0(tile, value / 4, value / 4, value);

            angle                     = 256 + j * ANGLE_45;
            g_ScratchPadVectors[0].vx = D_1F800034[0] + (((rsin(angle) * ((i << 4) + (g_FrameCount & 0xF)) * 5)) >> 16);
            g_ScratchPadVectors[0].vy = D_1F800034[1] + (((rcos(angle) * ((i << 4) + (g_FrameCount & 0xF)) * 5)) >> 16);
            g_ScratchPadVectors[0].vz = -0x340 - (rsin(((i << 4) + (g_FrameCount & 0xF)) * 5) >> 5);
            RotTransPers(g_ScratchPadVectors, (long*)&tile->x0, (long*)&p, (long*)&flag);

            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(TILE_1));
        }
    }

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_SET_DRAW_MODE(mode);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}
