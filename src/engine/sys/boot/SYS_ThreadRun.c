#include "engine/slus/slus.h"

/* Initializes the current thread to the thread table, then walks all four threads once. */
MATCH void SYS_ThreadRun(void) {
    g_SysCurrentThread = g_SysThreads;
    {
        int idle_state = SYS_THREAD_IDLE;

        do {
            switch (g_SysCurrentThread->state) {
                case SYS_THREAD_OPEN:
                    EnterCriticalSection();
                    g_SysCurrentThread->thread_id = OpenTh((long (*)())g_SysCurrentThread->entry, g_SysCurrentThread->stack, g_SysCurrentThread->gp);
                    ExitCriticalSection();
                    goto dispatch;

                case SYS_THREAD_YIELD:
                    if (--g_SysCurrentThread->countdown != 0) {
                        break;
                    }
                    /* fall through */

                case SYS_THREAD_SWITCH:
                dispatch:
                    g_SysCurrentThread->state = idle_state;
                    ChangeTh(g_SysCurrentThread->thread_id);
                    break;
            }

            g_SysCurrentThread++;
        } while (g_SysCurrentThread < g_SysThreads + SYS_THREAD_COUNT);
    }
}
