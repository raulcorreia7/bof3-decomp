#include "area135_14.h"

/* func_801F3308 */
MATCH void Area_BlackShipMarkersDrawCross(s32 x, s32 y, s32 z, s32 semitrans) {
    LINE_F2* p;
    s32      pos[3];

    p = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(p);
    pos[0] = x + 0x4000;
    pos[1] = y;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x0);
    pos[0] = x - 0x4000;
    pos[1] = y;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x1);
    setRGB0(p, SELF(Actor)->tint.bytes.rgb.r, 0, 0);
    SetSemiTrans(p, semitrans & BYTE_MASK);
    GFX_AddPrim(GFX_LAYER_EFFECT, 0x10);

    p = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(p);
    pos[0] = x;
    pos[1] = y + 0x4000;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x0);
    pos[0] = x;
    pos[1] = y - 0x4000;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x1);
    setRGB0(p, SELF(Actor)->tint.bytes.rgb.r, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, 0x10);
    SetSemiTrans(p, semitrans & BYTE_MASK);
}
