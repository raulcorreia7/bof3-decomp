/* area156: one source file; the bytes show no boundary inside this image. */
#include "overlays/area/worlds/world04.h"
#include "overlays/area/area.h"

#define AREA_CELL_CORNERS ((u8*)(AREA_MAP_BUNDLE + 1))

/* area156's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_WaveCells(void) {
    u8* map_width;
    u8* map_height;
    s32 offset_x;
    s32 offset_y;
    s32 cell_x;
    s32 cell_y;
    s32 delta_0;
    s32 delta_1;
    s32 angle_0;
    s32 angle_1;

    offset_x            = 0;
    map_height          = &AREA_MAP_BUNDLE->height;
    map_width           = &AREA_MAP_BUNDLE->width;
    g_AreaCameraOffsetZ = 0x5DC;
    angle_1             = 0x180;
    angle_0             = 0;
    cell_x              = COORD_INT(g_AreaCamera.scroll_x) - 20;
    cell_y              = COORD_INT(g_AreaCamera.scroll_y) - 20;
    for (offset_x = 0; offset_x < 35; offset_x++) {
        delta_0 = (rsin(((g_FrameCount << 7) + angle_0) & ANGLE_MASK) >> 10) -
                  (rsin((((g_FrameCount - 1) << 7) + angle_0) & ANGLE_MASK) >> 10);
        delta_1 = (rsin(((g_FrameCount << 7) + angle_1) & ANGLE_MASK) >> 10) -
                  (rsin((((g_FrameCount - 1) << 7) + angle_1) & ANGLE_MASK) >> 10);
        for (offset_y = 0; offset_y < 35; offset_y++) {
            if (cell_y + offset_y < 0 || cell_y + offset_y >= *map_height || cell_x + offset_x < 0 ||
                cell_x + offset_x >= *map_width) {
                continue;
            }
            /* The cell's four corner heights. */
            AREA_CELL_CORNERS[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_0;
            (AREA_CELL_CORNERS + 2)[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_0;
            (AREA_CELL_CORNERS + 1)[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_1;
            (AREA_CELL_CORNERS + 3)[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_1;
        }
        angle_1 += 0x180;
        angle_0 += 0x180;
    }

    COORD_INT(g_AreaFocus.z) = Area_HeightSample(g_PartyActors[0].pos.x.fixed, g_AreaFocus.y.fixed);
    g_PartyActors[0].vel.z   = 0;
    g_AreaCameraRefreshCount = 2;
}

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(156);
