#include "area197_13.h"

MATCH void func_801F2C48(void) {
    Vec3S32 from;
    Vec3S32 to;

    Area_ChimeraClearChips();
    Area_ChimeraClearDots();

    from.x = TO_COORD(2);
    from.y = TO_COORD(119);
    from.z = TO_COORD(-256);
    to.x   = TO_COORD(5);
    to.y   = TO_COORD(119);
    to.z   = TO_COORD(512);
    Area_ChimeraInitChips(0, 32, &from, &to);
    Area_ChimeraInitDots(0, 32, &from, &to);

    from.x = TO_COORD(5);
    from.y = TO_COORD(119);
    from.z = TO_COORD(-256);
    to.x   = TO_COORD(10);
    to.y   = TO_COORD(119);
    to.z   = TO_COORD(512);
    Area_ChimeraInitChips(32, 96, &from, &to);
    Area_ChimeraInitDots(32, 96, &from, &to);

    from.x = TO_COORD(10);
    from.y = TO_COORD(119);
    from.z = TO_COORD(-256);
    to.x   = TO_COORD(13);
    to.y   = TO_COORD(119);
    to.z   = TO_COORD(512);
    Area_ChimeraInitChips(96, 128, &from, &to);
    Area_ChimeraInitDots(96, 128, &from, &to);

    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
    SELF(Actor)->header.step = 0;
    SELF(Actor)->header.mode++;
}
