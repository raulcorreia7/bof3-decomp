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

/* Pointer-bearing structs grow on 64-bit hosts, so PS1 layout assertions and ABI typedefs only apply under TARGET_PSX. */
#if (defined(TARGET_PSX) && TARGET_PSX) || (!defined(TARGET_PSX) && defined(MATCHING) && MATCHING) || defined(__mips__)
#define DECOMP_PSX_ABI 1
#else
#define DECOMP_PSX_ABI 0
#endif

#if DECOMP_PSX_ABI
#define ASSERT_SIZE(type, expected_size)     DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size))
#define ASSERT_PSX_SIZE(type, expected_size) DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size))
#define PSX_SIZEOF(type)                     sizeof(type)

/* PsyQ 3.7's <stddef.h> shadows the compiler's and does not define offsetof. */
#define DECOMP_OFFSETOF(type, member)        ((size_t)&((type*)0)->member)

#define ASSERT_OFFSET(type, member, expected_offset)                         \
    DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                         DECOMP_OFFSETOF(type, member) == (expected_offset))
#define ASSERT_PSX_OFFSET(type, member, expected_offset)                     \
    DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                         DECOMP_OFFSETOF(type, member) == (expected_offset))

/* PsyQ has no boolean type; the game returns flags as an int. */
#if !defined(__cplusplus) && !defined(__bool_true_false_are_defined) && !defined(bool)
enum {
    false,
    true
};

typedef signed int bool;
#endif

/* clang-format off */
/* PS1 MIPS GCC 2.7.2 / PsyQ 3.7 ABI: 32-bit SDK integers and pointer-sized integers are long. */
typedef signed char        s8;
typedef signed short       s16;
typedef signed long        s32;
typedef signed long long   s64;

typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned long      u32;
typedef unsigned long long u64;

typedef signed long        sptr;
typedef unsigned long      uptr;
/* clang-format on */
#else
/* Fixed-layout records assert identical size and offsets on PS1 and host; pointer-bearing runtime records use
 * ASSERT_PSX_SIZE / ASSERT_PSX_OFFSET and still record PSX_SIZEOF(type) for host row sizing. */
#ifndef ASSERT_SIZE
#define ASSERT_SIZE(type, expected_size)                         \
    DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size)); \
    enum {                                                       \
        DECOMP_JOIN(psx_sizeof_, type) = (expected_size)         \
    }
#endif
#ifndef ASSERT_PSX_SIZE
#define ASSERT_PSX_SIZE(type, expected_size)                     \
    DECOMP_STATIC_ASSERT(type, sizeof(type) >= (expected_size)); \
    enum {                                                       \
        DECOMP_JOIN(psx_sizeof_, type) = (expected_size)         \
    }
#endif
#define PSX_SIZEOF(type) DECOMP_JOIN(psx_sizeof_, type)

#ifndef DECOMP_OFFSETOF
#ifdef offsetof
#define DECOMP_OFFSETOF(type, member) offsetof(type, member)
#elif defined(__GNUC__) || defined(__clang__)
#define DECOMP_OFFSETOF(type, member) __builtin_offsetof(type, member)
#else
#define DECOMP_OFFSETOF(type, member) ((size_t)&((type*)0)->member)
#endif
#endif

#ifndef ASSERT_OFFSET
#define ASSERT_OFFSET(type, member, expected_offset)                         \
    DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                         DECOMP_OFFSETOF(type, member) == (expected_offset))
#endif
#ifndef ASSERT_PSX_OFFSET
#define ASSERT_PSX_OFFSET(type, member, expected_offset)                      \
    DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)), 1)
#endif

/* C23 and C++ define bool, true and false themselves; C99+ host builds use <stdbool.h>. */
#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L)
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#include <stdbool.h>
#elif !defined(__bool_true_false_are_defined) && !defined(bool)
enum {
    false,
    true
};

typedef signed int bool;
#endif
#endif

/* clang-format off */
#if defined(DECOMP_TYPES_HEADER)
#include DECOMP_TYPES_HEADER
#elif !defined(DECOMP_CUSTOM_TYPES)
#if defined(__INT8_TYPE__) && defined(__UINTPTR_TYPE__)
/* GCC and Clang predefine exact-width types without pulling in glibc <stdint.h> / <gnu/stubs-32.h>. */
typedef __INT8_TYPE__      s8;
typedef __INT16_TYPE__     s16;
typedef __INT32_TYPE__     s32;
typedef __INT64_TYPE__     s64;

typedef __UINT8_TYPE__     u8;
typedef __UINT16_TYPE__    u16;
typedef __UINT32_TYPE__    u32;
typedef __UINT64_TYPE__    u64;

typedef __INTPTR_TYPE__    sptr;
typedef __UINTPTR_TYPE__   uptr;
#else
/* Fallback for compilers without predefined width macros (such as MSVC). */
#include <stdint.h>
typedef int8_t             s8;
typedef int16_t            s16;
typedef int32_t            s32;
typedef int64_t            s64;

typedef uint8_t            u8;
typedef uint16_t           u16;
typedef uint32_t           u32;
typedef uint64_t           u64;

typedef intptr_t           sptr;
typedef uintptr_t          uptr;
#endif
#endif
/* clang-format on */
#endif

/* clang-format off */
#ifndef OT_TYPE
typedef uptr               OT_TYPE;
#define OT_TYPE OT_TYPE
#endif
#ifndef O_TAG
typedef uptr               O_TAG;
#define O_TAG O_TAG
#endif

typedef float              f32;
typedef double             f64;
/* clang-format on */

/* A handler-table cell: the function pointer on the PS1, and the function's 32-bit PS1 code address on hosts, so a
 * table has its PS1 layout on every target. Tables list GUEST_CELL(function) and call through CALL_GUEST (match.h). */
/* GUEST_CELL_OF(type) is the cell of a table whose handlers have another signature: listed with GUEST_CELL_AS and
 * called through CALL_GUEST_AS. */
#if DECOMP_PSX_ABI
typedef void (*GuestCallback)(void);
#define GUEST_CELL_OF(type) type
#else
typedef u32 GuestCallback;
#define GUEST_CELL_OF(type) u32
#endif

/* A halfword or word read or written through another object's storage (the LO and HI macros of common/util.h), and
 * a pointer cell read as an address (uptr_alias) or as a byte cursor (s8_cursor_alias).
 * Hosts mark them may_alias so the access is defined under strict aliasing; the PS1 compiler predates the attribute
 * and sees plain integers. */
#if !DECOMP_PSX_ABI && (defined(__GNUC__) || defined(__clang__))
typedef s16 __attribute__((__may_alias__))  s16_alias;
typedef u16 __attribute__((__may_alias__))  u16_alias;
typedef s32 __attribute__((__may_alias__))  s32_alias;
typedef u32 __attribute__((__may_alias__))  u32_alias;
typedef uptr __attribute__((__may_alias__)) uptr_alias;
typedef s8* __attribute__((__may_alias__))  s8_cursor_alias;
#else
typedef s16  s16_alias;
typedef u16  u16_alias;
typedef s32  s32_alias;
typedef u32  u32_alias;
typedef uptr uptr_alias;
typedef s8*  s8_cursor_alias;
#endif

DECOMP_STATIC_ASSERT(s8_width, sizeof(s8) == 1);
DECOMP_STATIC_ASSERT(s16_width, sizeof(s16) == 2);
DECOMP_STATIC_ASSERT(s32_width, sizeof(s32) == 4);
DECOMP_STATIC_ASSERT(s64_width, sizeof(s64) == 8);
DECOMP_STATIC_ASSERT(u8_width, sizeof(u8) == 1);
DECOMP_STATIC_ASSERT(u16_width, sizeof(u16) == 2);
DECOMP_STATIC_ASSERT(u32_width, sizeof(u32) == 4);
DECOMP_STATIC_ASSERT(u64_width, sizeof(u64) == 8);
DECOMP_STATIC_ASSERT(sptr_width, sizeof(sptr) == sizeof(void*));
DECOMP_STATIC_ASSERT(uptr_width, sizeof(uptr) == sizeof(void*));

#undef DECOMP_PSX_ABI

#endif
