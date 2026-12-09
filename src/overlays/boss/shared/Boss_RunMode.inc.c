/* Shared by 34 units; verify every image after a change. */
/* func_800C1804 (boss002, boss008, boss012, boss014, boss015, boss017, boss022, boss024, boss028, boss029, boss030, boss031, boss032, boss033, boss037, boss038, boss040, boss042, boss049), func_800C1810 (boss036, boss050, boss052), func_800C1814 (boss051), func_800C181C (boss013, boss021, boss034, boss035), func_800C1820 (boss001, boss007), func_800C1838 (boss054), func_800C184C (boss018), func_800C1850 (boss025), func_800C1860 (boss004), func_800C1864 (boss055) */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossModeHandlers, mode, g_Self);
}
