#include "scena00_00.h"

/* The overlay's leading words: the EMI loader's cached id and the line colour. */
/* D_801F6C00 */
const OverlayHeader g_SceneOverlayHeader = {0x105};
/* D_801F6C04 */
const RGBU8         g_SceneFuseLineColor = {0xC0, 0xC0, 0xC0};
static const u8     s_SceneFuseLinePad   = 0x65;
