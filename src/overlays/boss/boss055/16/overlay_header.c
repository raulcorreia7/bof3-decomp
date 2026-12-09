#include "boss055_16.h"

/* D_800C1800 */
OverlayHeader               g_EmiOverlayHeader = {0x140};
Boss055ScriptIds D_800C1804 ALIGNED(4)         = {
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 1}
};
Boss055ScriptIds D_800C1810 ALIGNED(4) = {
    {1, 3, 5, 3, 3, 3, 3, 3, 3, 3}
};
Boss055ScriptIds D_800C181C ALIGNED(4) = {
    {0, 2, 4, 2, 2, 2, 2, 2, 2, 2}
};
Boss055ScriptIds D_800C1828 ALIGNED(4) = {
    {0, 2, 0, 4, 0, 5, 0, 0, 0, 0}
};
Boss055ScriptIds D_800C1834 ALIGNED(4) = {
    {0, 0, 5, 0, 0, 0, 0, 0, 0, 0}
};
Boss055ScriptIds D_800C1840 ALIGNED(4) = {
    {0, 0, 0, 0, 4, 0, 0, 2, 0, 3}
};
GuestCallback D_800C184C[3]            = {GUEST_CELL(Boss_InitHolocaustOverlay), GUEST_CELL(Boss_WaitHolocaustOverlay),
                                          GUEST_CELL(Boss_EndHolocaustOverlay)};
Boss055ScriptIds D_800C1858 ALIGNED(4) = {
    {0, 0, 0, 0, 0, 0, 0, 2, 1, 3}
};
