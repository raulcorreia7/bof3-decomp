/* Draws the same pillar of light as Area_DrawLightPillar, with the camera matrix in a local of its own. */
#include "overlays/area/shared/Area_DrawLightPillarBody.inc.c"

/* func_801F3980 (area145), func_801F2D60 (area100) */
MATCH static void Area_DrawMatrixLightPillar(s32* pos) {
    AREA_DRAW_LIGHT_PILLAR_BODY(MATRIX matrix;, &matrix)
}
