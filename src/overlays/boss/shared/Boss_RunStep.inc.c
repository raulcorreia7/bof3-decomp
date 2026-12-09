/* Shared by 19 units; verify every image after a change. */
/* func_800C18A0 (boss002, boss008, boss017, boss028, boss031, boss033), func_800C18AC (boss032), func_800C18B4 (boss012), func_800C18B8 (boss021, boss034, boss036, boss052), func_800C18BC (boss001, boss051), func_800C18F4 (boss022), func_800C1960 (boss055), func_800C197C (boss025), func_800C19C0 (boss004), func_800C1FF8 (boss018) */
MATCH static void Boss_RunStep(void) {
    SYS_DISPATCH_TASK_CELL(g_BossStepHandlers, step, g_Self);
}
