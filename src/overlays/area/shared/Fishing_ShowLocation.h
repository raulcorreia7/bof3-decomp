MATCH void Fishing_ShowLocation(void) {
    if (g_GameLastAreaId == AREA_ID_CHECKPOINT_BRIDGE) {
        g_GameFlags &= 0xDFFF;
    }
}
