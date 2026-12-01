MATCH s32 func_801F2C04(void) {
    Actor* record;

    record = g_ScriptWorkRecord;
    MESSAGE_REQUEST_CLEAR();
    record->vars[0] = AREA_SELECTION_FIRST[g_UIMessageChoice * 2];
    /* FAKE: retail reloads the selection after the 0x18 store. */
    FAKE_KEEP_ORDER();
    record->vars[1] = AREA_SELECTION_SECOND[g_UIMessageChoice * 2];
}
