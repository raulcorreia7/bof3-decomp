/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_TorchGaugeUpdate(void) {
    AREA_UPDATE_TORCH_GAUGE(!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE), (g_Game.members[0].timer == 0), Area_TorchGaugeDrawSprite, Area_TorchGaugeDrawBar);
}
