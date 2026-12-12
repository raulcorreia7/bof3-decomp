#ifndef ENGINE_SDK_SPU_H
#define ENGINE_SDK_SPU_H

#include "platform/types.h"

/* LIBSPU's register base and software key mask in SLUS. */
/* D_80183AB0 */
extern volatile u16* _spu_RXX;
/* D_80183B18 */
extern u32           _spu_keystat;

#endif
