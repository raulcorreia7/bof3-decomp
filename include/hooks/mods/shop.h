#ifndef HOOKS_MODS_SHOP_H
#define HOOKS_MODS_SHOP_H

#include "hooks/mods/dispatch.h"

#if MATCHING

  #define HOOK_ZENNY_CAP_AND_RETURN(zenny, sum)            ((void)0)
  #define HOOK_PARTY_ADD_ZENNY(zenny, amount, skip_earned) ((void)0)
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
  #define HOOK_LIMIT_ITEM_CLAMPED()               ITEM_STACK_MAX
  #define HOOK_SHOP_CLAMP_PRICE(price)            (price)
  #define HOOK_SHOP_ADD_TEN_CLAMPED(count, max_c) ((count) + 0xA)
  #define HOOK_INN_COST_VALUE(base, area_id)      (base)
  #define HOOK_INN_SPEND_OR_FAIL(zenny, base, area_id, ok_body, fail_body) \
      if (*(zenny) >= (base)) {                                            \
          ok_body                                                          \
      }                                                                    \
      fail_body

#else

  #include "platform/safe_math.h"

SEAM_HELPER static inline int Hook_ClampZenny(u32* zenny, u32 sum, u32 zenny_limit) {
    if (zenny_limit < sum) {
        zenny[0] = zenny_limit;
        return 1;
    }
    return 0;
}

SEAM_HELPER static inline u8 Hook_ClampItemStackLimit(s32 raw_limit) {
    return ClampU8(raw_limit, 1u, 255u);
}

SEAM_HELPER static inline s32 Hook_ClampNonNegCost(s32 raw_cost) {
    return MaxS32(raw_cost, 0);
}

SEAM_HELPER static inline void Hook_ShopClampBuyCount(s32 held, s32 stack_cap, u8* count_out, s32* max_out) {
    s32 cap = (s32)Hook_ClampItemStackLimit(stack_cap);
    if (held >= cap) {
        *count_out = 0;
        *max_out   = 0;
    } else if ((cap - held) < *max_out) {
        *max_out   = cap - held;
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

  #define HOOK_PARTY_ADD_ZENNY(zenny, amount, skip_earned)                                    \
      do {                                                                                    \
          u32 hook_limit__ = (u32)HOOK_VALUE(HOOK_LIMIT_ZENNY, HOOK_CAP(zenny, 0x98967FU));   \
          u32 hook_sum__   = AddSatU32((zenny)[0], (u32)(amount), 0xFFFFFFFFU);               \
          (zenny)[0]       = hook_sum__ > hook_limit__ ? hook_limit__ : hook_sum__;           \
          if (((skip_earned) & BYTE_MASK) == 0) {                                             \
              g_TotalZennyEarned = AddSatU32(g_TotalZennyEarned, (u32)(amount), 0xFFFFFFFFU); \
          }                                                                                   \
          if (hook_limit__ < hook_sum__) {                                                    \
              (zenny)[0] = hook_limit__;                                                      \
              return 0;                                                                       \
          }                                                                                   \
          return 1;                                                                           \
      } while (0)

  #define HOOK_LIMIT_ITEM_CLAMPED()                                                               \
      Hook_ClampItemStackLimit((s32)HOOK_VALUE(HOOK_LIMIT_ITEM, HOOK_CAP(stack, ITEM_STACK_MAX)))

  #define HOOK_SHOP_CLAMP_PRICE(price)            Hook_ClampNonNegCost((s32)(price))

SEAM_HELPER static inline u8 Hook_ShopAddTenClamped(u8 count, s32 max_c) {
    return (u8)MinU32((u32)count + 10u, (u32)(u8)max_c);
}

  #define HOOK_SHOP_ADD_TEN_CLAMPED(count, max_c) Hook_ShopAddTenClamped((count), (max_c))

  #define HOOK_SHOP_CLAMP_BUY_COUNT(held, count_out, max_out)                                  \
      Hook_ShopClampBuyCount((held), (s32)HOOK_LIMIT_ITEM_CLAMPED(), &(count_out), &(max_out))

  #define HOOK_INN_COST_VALUE(base, area_id) Hook_ClampNonNegCost((s32)HOOK_VALUE(HOOK_INN_COST, (base), (area_id)))

  #define HOOK_INN_SPEND_OR_FAIL(zenny, base, area_id, ok_body, fail_body)   \
      do {                                                                   \
          u32 hook_inn_cost__ = (u32)HOOK_INN_COST_VALUE((base), (area_id)); \
          if (*(zenny) >= hook_inn_cost__) {                                 \
              SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));                     \
              *(zenny) -= hook_inn_cost__;                                   \
              g_MenuPhaseState += 2;                                         \
              return;                                                        \
          }                                                                  \
          fail_body                                                          \
      } while (0)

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
