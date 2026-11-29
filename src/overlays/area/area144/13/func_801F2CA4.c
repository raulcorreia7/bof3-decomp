#include "area144_13.h"

MATCH void func_801F2CA4(void) {
    if (Area_DragnierStepPanes() == 0) {
        Area_DragnierFadePanes();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(Actor)->header.mode++;
    }
}
