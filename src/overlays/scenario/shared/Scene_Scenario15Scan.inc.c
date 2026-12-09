/* Shared by 2 units; verify every image after a change. */
/* func_801D0DA4 (sce15ef2), func_801D1588 (sce15ef3) */
MATCH static void Scene_Scenario15ScanUpdate(void) {
    SYS_DISPATCH_TASK_CELL(g_SceneScenario15ScanModeHandlers, mode, g_Self);
}

/* Loads the work x coordinate with 300 and clears its timer, removes the scan bars and steps the handler. */
/* func_801D15CC (sce15ef3), func_801D0DE8 (sce15ef2) */
MATCH void Scene_EndScan(void) {
    Actor* work;

    work           = SELF(Actor);
    work->screen_x = 300;
    work->timer    = 0;
    Scene_ClearScanBars();
    SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
}
