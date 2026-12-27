#ifndef HOOKS_MODS_SHOP_H
#define HOOKS_MODS_SHOP_H

#include "hooks/mods/dispatch.h"

#if MATCHING

  #define HOOK_ZENNY_CAP_AND_RETURN(zenny, sum) ((void)0)
  #define HOOK_SHOP_CLAMP_BUY_COUNT(held, count_out, max_out)           \
      if ((u8)(held) >= 100) {                                          \
          (count_out) = 0;                                              \
          (max_out)   = 0;                                              \
      } else if ((u8)(HOOK_CAP(stack, 99) - (held)) < (u32)(max_out)) { \
          (max_out) = (u8)(HOOK_CAP(stack, 99) - (held));               \
          if ((max_out) != 0) {                                         \
              (count_out) = 1;                                          \
          } else {                                                      \
              (count_out) = 0;                                          \
          }                                                             \
      }
  #define HOOK_SKILL_INK_MOVE(add_call, slot_lvalue) \
      add_call;                                      \
      (slot_lvalue) = 0

#else

SEAM_HELPER static inline int Hook_ClampZenny(u32* zenny, u32 sum, u32 zenny_limit) {
    if (zenny_limit < sum) {
        zenny[0] = zenny_limit;
        return 1;
    }
    return 0;
}

SEAM_HELPER static inline void Hook_ShopClampBuyCount(s32 held, s32 stack_cap, u8* count_out, s32* max_out) {
    if (held >= stack_cap) {
        *count_out = 0;
        *max_out   = 0;
    } else if ((stack_cap - held) < *max_out) {
        *max_out   = stack_cap - held;
        *count_out = (*max_out != 0) ? 1 : 0;
    }
}

  #define HOOK_ZENNY_CAP_AND_RETURN(zenny, sum)                                                                 \
      do {                                                                                                      \
          if (Hook_ClampZenny((zenny), (sum), (u32)HOOK_VALUE(HOOK_LIMIT_ZENNY, HOOK_CAP(zenny, 0x98967FU)))) { \
              return 0;                                                                                         \
          }                                                                                                     \
          return 1;                                                                                             \
      } while (0)

  #define HOOK_SHOP_CLAMP_BUY_COUNT(held, count_out, max_out)                                                         \
      Hook_ShopClampBuyCount((held), (s32)HOOK_VALUE(HOOK_LIMIT_ITEM, HOOK_CAP(stack, ITEM_STACK_MAX)), &(count_out), \
                             &(max_out))

SEAM_HELPER static inline int Hook_ShouldClearSkillInk(s32 added, int keep_on_full) {
    return added != 0 || !keep_on_full;
}

  #define HOOK_SKILL_INK_MOVE(add_call, slot_lvalue)                                             \
      do {                                                                                       \
          if (Hook_ShouldClearSkillInk((add_call), HOOK_FIX(HOOK_FIX_SKILL_INK_KEEP_ON_FULL))) { \
              (slot_lvalue) = 0;                                                                 \
          }                                                                                      \
      } while (0)

#endif

#endif /* HOOKS_MODS_SHOP_H */
