#ifndef HOOKS_OVERLAY_H
#define HOOKS_OVERLAY_H

#include "platform/config.h"
#include "platform/types.h"

#if MATCHING && (defined(DECOMP_EMI_LOAD_ENTRY) || defined(DECOMP_AREA_LOAD_REF) || defined(DECOMP_WORLD_MAP_REF) || \
                 defined(DECOMP_COPY_KERNEL_ENTRY))
#error "Host overlay hooks are invalid in a matching build"
#endif

#ifndef DECOMP_EMI_LOAD_ENTRY
#if TARGET_PSX
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
#else
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) ((void)(load_arg), (void)(first_word), (void)(sz), 0)
#endif
#endif

#ifndef DECOMP_AREA_LOAD_REF
#define DECOMP_AREA_LOAD_REF(id, sym) ((void*)&(sym))
#endif

#ifndef DECOMP_WORLD_MAP_REF
#define DECOMP_WORLD_MAP_REF(id, sym) (&(sym))
#endif

#ifndef DECOMP_COPY_KERNEL_ENTRY
#define DECOMP_COPY_KERNEL_ENTRY ((uptr)0)
#endif

#endif /* HOOKS_OVERLAY_H */
