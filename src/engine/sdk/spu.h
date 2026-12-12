#ifndef ENGINE_SDK_SPU_H
#define ENGINE_SDK_SPU_H

#include "platform/types.h"

#define SPU_VOICE_COUNT 24

/* One hardware voice, from SPU_V0_VOL_L through SPU_V0_REPEAT. */
typedef struct SpuVoiceRegisters {
    u16 volume_left;
    u16 volume_right;
    u16 pitch;
    u16 start_address;
    u16 adsr_low;
    u16 adsr_high;
    u16 envelope;
    u16 repeat_address;
} SpuVoiceRegisters;

ASSERT_SIZE(SpuVoiceRegisters, 0x10);
ASSERT_OFFSET(SpuVoiceRegisters, envelope, 0xC);

/* D_80183AB0 */
extern volatile SpuVoiceRegisters* _spu_RXX;
/* D_80183B18 */
extern u32                         _spu_keystat;

#endif
