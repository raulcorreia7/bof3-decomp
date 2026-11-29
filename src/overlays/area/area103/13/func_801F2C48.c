#include "area103_13.h"

MATCH void func_801F2C48(void) {
    Area_ZubloInitSpirals();
    SELF(Actor)->timer  = 128;
    SELF(Actor)->unk_0A = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(512);
    SND_SEPlay(522);
}
