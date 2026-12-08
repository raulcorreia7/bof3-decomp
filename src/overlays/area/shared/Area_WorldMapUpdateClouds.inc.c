/* The world map cloud layer: drifts it down the map and draws it over the cells around its position, with the image's g_WorldMapCloudTexture. */
#include "overlays/area/shared/Area_WorldMapUpdateCloudsBody.inc.c"

/* func_801F4628 (area152), func_801F469C (area033), func_801F46D4 (area151), func_801F4768 (area045, area115), func_801F4798 (area087), func_801F47A0 (area065), func_801F52C8 (area088) */
MATCH static void Area_WorldMapUpdateClouds(void) {
    AREA_WORLDMAP_UPDATE_CLOUDS_BODY(g_WorldMapCloudTexture.u_origin, g_WorldMapCloudTexture.v_origin,
                                     g_WorldMapCloudTexture.cell_size)
}
