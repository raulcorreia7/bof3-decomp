#include "match/match.h"
#include "psx/psyq.h"

/* Native builds supply the SDK entry point through the host platform. */
#if DECOMP_PSX_ABI
extern volatile u16* _spu_RXX;
extern u32           _spu_keystat;

/* Report key and envelope state for the lowest selected voice, or -1 for no valid voice. */
/* func_801682E0 */
MATCH s32 SpuGetKeyStatus(u32 voice_bit) {
    s32 voice = -1;
    s32 i;
    u16 envelope;

    for (i = 0; i < 24; i++) {
        if (voice_bit & SPU_KEYCH(i)) {
            voice = i;
            break;
        }
    }
    if (voice == -1) {
        return -1;
    }

    /* The current envelope is halfword six of each eight-halfword voice block. */
    envelope = _spu_RXX[voice * 8 + 6];
    if (_spu_keystat & SPU_KEYCH(voice)) {
        return envelope ? SPU_ON : SPU_ON_ENV_OFF;
    }
    return envelope ? SPU_OFF_ENV_ON : SPU_OFF;
}
#endif
