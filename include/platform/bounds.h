#ifndef PLATFORM_BOUNDS_H
#define PLATFORM_BOUNDS_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/*
 * Organic pointer, index, and 2D grid bounds helpers.
 *
 * Under MATCHING=1 every helper expands to the exact retail expression or
 * no-op so GCC 2.7.2 emits byte-identical PS1 machine code. Under !MATCHING
 * each value helper is a typed static inline function with single-evaluation
 * semantics and explicit control-flow guards.
 */
#if MATCHING

  #define InBounds(index, count)                1
  #define SafeIndex(index, count, fallback)     (index)
  #define ReadU8(table, count, index, fallback) ((table)[(index)])
  #define GridInBounds(x, y, width, height)     1
  #define GridReadU8(grid, x, y, width, height) (((grid) + (y) * (width))[x])
  #define GridWriteU8(grid, x, y, width, height, val) \
      do {                                            \
          ((grid) + (y) * (width))[x] = (val);        \
      } while (0)

  #define ReturnIfNull(ptr)                 ((void)0)
  #define ReturnValueIfNull(ptr, ret)       ((void)0)
  #define ReturnIfOob(idx, limit)           ((void)0)
  #define ReturnIfZero(value)               ((void)0)
  #define ReturnValueIfZero(value, ret)     ((void)0)
  #define BreakIfOob(idx, limit)            ((void)0)
  #define ReturnValueIfOob(idx, limit, ret) ((void)0)

#else

/* Only full actor rows in the selected pool have a script slot. */
PORT_HELPER static inline s32 Port_ActorSlot(const void* actor, const void* pool, size_t stride, u32 count,
                                             s32 fallback) {
    uptr bytes = (uptr)actor - (uptr)pool;
    if (bytes >= count * stride || bytes % stride != 0) {
        return fallback;
    }
    return (s32)(bytes / stride);
}

PORT_HELPER static inline int InBounds(u32 index, u32 count) {
    return index < count;
}

PORT_HELPER static inline u32 SafeIndex(u32 index, u32 count, u32 fallback) {
    return InBounds(index, count) ? index : fallback;
}

PORT_HELPER static inline u8 ReadU8(const u8* table, u32 count, u32 index, u8 fallback) {
    return table != NULL && InBounds(index, count) ? table[index] : fallback;
}

PORT_HELPER static inline int GridInBounds(s32 x, s32 y, s32 width, s32 height) {
    return width > 0 && height > 0 && x >= 0 && y >= 0 && x < width && y < height;
}

PORT_HELPER static inline u8 GridReadU8(const u8* grid, s32 x, s32 y, s32 width, s32 height) {
    if (grid == NULL || !GridInBounds(x, y, width, height)) {
        return 0u;
    }
    return grid[(size_t)y * (size_t)width + (size_t)x];
}

PORT_HELPER static inline void GridWriteU8(u8* grid, s32 x, s32 y, s32 width, s32 height, u8 value) {
    if (grid == NULL || !GridInBounds(x, y, width, height)) {
        return;
    }
    grid[(size_t)y * (size_t)width + (size_t)x] = value;
}

  #define ReturnIfNull(ptr)    \
      do {                     \
          if ((ptr) == NULL) { \
              return;          \
          }                    \
      } while (0)

  #define ReturnValueIfNull(ptr, ret) \
      do {                            \
          if ((ptr) == NULL) {        \
              return (ret);           \
          }                           \
      } while (0)

  #define ReturnIfOob(idx, limit)          \
      do {                                 \
          if (!InBounds((idx), (limit))) { \
              return;                      \
          }                                \
      } while (0)

  #define ReturnIfZero(value) \
      do {                    \
          if ((value) == 0) { \
              return;         \
          }                   \
      } while (0)

  #define ReturnValueIfZero(value, ret) \
      do {                              \
          if ((value) == 0) {           \
              return (ret);             \
          }                             \
      } while (0)

  #define BreakIfOob(idx, limit)       \
      if (!InBounds((idx), (limit))) { \
          break;                       \
      } else                           \
          (void)0

  #define ReturnValueIfOob(idx, limit, ret) \
      do {                                  \
          if (!InBounds((idx), (limit))) {  \
              return (ret);                 \
          }                                 \
      } while (0)

#endif

#endif /* PLATFORM_BOUNDS_H */
