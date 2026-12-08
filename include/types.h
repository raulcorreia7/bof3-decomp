#ifndef TYPES_H
#define TYPES_H

/* A record asserts its size and each known member offset where it is declared, so a wrong layout fails the build. */

#include <stddef.h>

/*
 * C89-compatible compile-time assertions. The assertion's identifier comes
 * from what it asserts - the type, plus the member for ASSERT_OFFSET - never
 * from __LINE__, so two headers can be included together whatever line their
 * assertions sit on. A name is asserted once per translation unit, and `type`
 * must be one identifier (a typedef name), because it is pasted into it.
 */
#define DECOMP_JOIN_IMPL(a, b)                a##b
#define DECOMP_JOIN(a, b)                     DECOMP_JOIN_IMPL(a, b)

#define DECOMP_STATIC_ASSERT(name, condition) typedef char DECOMP_JOIN(static_assertion_, name)[(condition) ? 1 : -1]

/* Pointer-bearing structs grow on 64-bit hosts, so PS1 layout assertions only fire under TARGET_PSX. */
#if (defined(TARGET_PSX) && TARGET_PSX) || (!defined(TARGET_PSX) && defined(MATCHING) && MATCHING)
#define ASSERT_SIZE(type, expected_size) DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size))

/* PsyQ 3.7's <stddef.h> shadows the compiler's and does not define offsetof. */
#define DECOMP_OFFSETOF(type, member)    ((size_t)&((type*)0)->member)

#define ASSERT_OFFSET(type, member, expected_offset)                         \
    DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                         DECOMP_OFFSETOF(type, member) == (expected_offset))
#else
#define ASSERT_SIZE(type, expected_size) DECOMP_STATIC_ASSERT(type, 1)

#define DECOMP_OFFSETOF(type, member)    ((size_t)&((type*)0)->member)

#define ASSERT_OFFSET(type, member, expected_offset)                          \
    DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)), 1)
#endif

/* PsyQ has no boolean type; the game returns flags as an int. C23 and C++ define bool,
 * true and false themselves, so this is only for older C. */
#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L)
enum {
    false,
    true
};

typedef signed int bool;
#endif

/* clang-format off */
/* The SDK declares its 32-bit values as long. s32 and u32 are long wherever long is 32 bits
 * (PS1, i686), so they are the SDK's type; elsewhere they stay 32 bits wide as int. */
#if defined(__mips__) || (defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ == 4)
typedef signed long        s32;
typedef unsigned long      u32;
#else
typedef signed int         s32;
typedef unsigned int       u32;
#endif

typedef signed char        s8;
typedef signed short       s16;
typedef signed long long   s64;

typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned long long u64;

typedef float              f32;
typedef double             f64;

/* Pointer-sized integers: 32-bit on PS1/i686 (matching s32/u32), 64-bit on 64-bit hosts. */
#if defined(_WIN64)
typedef s64 sptr;
typedef u64 uptr;
#else
typedef signed long   sptr;
typedef unsigned long uptr;
#endif

#endif
