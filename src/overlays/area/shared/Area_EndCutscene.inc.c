/* Clears scene event flag 0x46 and returns the area scene mode to its idle value. */
/* func_801F39A4 (area148), func_801F3F28 (area167) */
MATCH static void Area_EndCutscene(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x46);
    g_AreaSceneMode = 0;
}
