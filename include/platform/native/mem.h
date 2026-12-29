#ifndef PLATFORM_NATIVE_MEM_H
#define PLATFORM_NATIVE_MEM_H

#include "platform/types.h"

/* The native slot runtime or a port supplies the guest address map.
 * Compile-only probes use the identity mapping. */
#ifndef PSX_ADDR
  #define PSX_ADDR(address) ((uptr)(address))
#endif

#ifndef PSX_GUEST_ADDR
/* Only an identity-mapped guest address fits this fallback. A relocated
 * port supplies its own inverse mapping for host objects. */
PORT_HELPER static inline u32 Port_IdentityGuestAddress(uptr address) {
    u32 guest = (u32)address;
    return address == guest ? guest : 0;
}

  #define PSX_GUEST_ADDR(ptr) Port_IdentityGuestAddress((uptr)(ptr))
#endif

#define g_Self (g_ScratchPad.self)

#endif
