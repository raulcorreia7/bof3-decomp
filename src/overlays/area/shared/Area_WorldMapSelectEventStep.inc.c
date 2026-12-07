/* Reset the message request, then set the scene event step the menu selection picks. One source for the world area overlays. */
static inline void Area_WorldMapSelectEventStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        g_SaveData.scene_event.step = 2;
    } else if (g_UIMessageChoice == 1) {
        g_SaveData.scene_event.step = 0xA;
    } else {
        g_SaveData.scene_event.step = 0x14;
    }
}
