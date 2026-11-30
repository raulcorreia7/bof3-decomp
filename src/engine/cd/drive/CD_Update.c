#include "engine/slus/slus.h"
#include "common/copy.h"

/* Snapshots the target-local EMI callback table and invokes the callback selected by the current loader mode. */
MATCH void CD_Update(void) {
    Cpy16*       dest;
    const Cpy16* src;
    const Cpy16* end;
    Callback     callbacks[CD_STATE_COUNT];

    dest = (Cpy16*)callbacks;
    src  = (const Cpy16*)g_CDStateHandlers;
    end  = src + 2;
    do {
        *dest = *src;
        src++;
        dest++;
    } while (src != end);
    *(u32*)(dest) = src->w[0];

    callbacks[g_CDState]();
}
