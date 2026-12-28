#ifndef HOOKS_SAFETY_H
#define HOOKS_SAFETY_H

#include "platform/attributes.h"
#include "platform/bounds.h"
#include "platform/config.h"
#include "platform/safe_math.h"
#include "platform/types.h"

/*
 * Root-cause safety and retail-bugfix seams for SLUS/engine code.
 *
 * Under MATCHING=1 every macro expands to the exact retail C expression or a
 * no-op so GCC 2.7.2 emits byte-identical PS1 machine code. Under !MATCHING
 * each value helper is a typed PORT_HELPER static inline function with strict
 * sign-conversion safety under both C90/C11 and C++23.
 */
#if MATCHING

  #define SAFETY_ENCOUNTER_RATE(entry) ((entry)->rate)
  #define SAFETY_ENCOUNTER_FIND_ZONE_RETURN(zones_list, list_count, zones_base, zone_count, zone_size, area_id, bx, \
                                            by)                                                                     \
      ((void)0)
  #define SAFETY_ENCOUNTER_HOLY_MANTLE(total)     ((total) * 2)
  #define SAFETY_VALIDATE_ACTOR_SLOT(slot, count) (slot)
  #define SAFETY_ENCOUNTER_NUDGE_COMMIT(i, count, out_x, out_y, x_val, y_val) \
      (out_x) = (x_val);                                                      \
      (out_y) = (y_val)
  #define SAFETY_ENCOUNTER_PARTY_LIMIT(count, max_count)                  (count)

  #define SAFETY_TEXT_RETURN_IF_EMPTY_RUN(count, str)                     ((void)0)
  #define SAFETY_TEXT_RETURN_IF_EMPTY_CSTR(str)                           ((void)0)
  #define SAFETY_TEXT_GLYPH_OFFSET(ch, first_char)                        ((ch) - (first_char))
  #define SAFETY_TEXT_IF_IN_BOUNDS(idx, limit, body)                      body
  #define SAFETY_IF_NOT_NULL(ptr, body)                                   body
  #define SAFETY_TEXT_IF_HAS_NEXT_BYTE(count, body)                       body

  #define SAFETY_MSG_NO_WAIT_SHOULD_LOOP(flags, mask, state, run_state)   ((flags) & (mask))
  #define SAFETY_MSG_RETURN_AFTER_CONFIRM()                               ((void)0)
  #define SAFETY_MSG_RETURN_IF_NEG_INDEX(idx)                             ((void)0)
  #define SAFETY_MSG_RETURN_IF_NONE(req, none_val)                        ((void)0)
  #define SAFETY_AREA_LOAD(loads, area_id)                                ((loads)[(area_id)])
  #define SAFETY_AREA_SCRIPT_TEST_OR_FALSE(table, count, idx, cursor_ptr) ((table)[(idx)](cursor_ptr) & BYTE_MASK)
  #define SAFETY_DEFAULT_STMT(stmt)
  #define SAFETY_SETUP_PLACE_INDEX(member, area_id, idx)                                                         \
      (member).u.field.index = PSX_PACK_ADDR(((uptr*)((AreaLoad*)g_AreaLoads[(area_id)])->actor_indices)[(idx)])
  #define SAFETY_MSG_DISPATCH_AREA_STEP(loads, area_id, area_count, step_id) \
      ((AreaLoad*)(loads)[(area_id)])->steps[(step_id)]()

  #define SAFETY_GFX_QUEUE_LIMIT(count, cap) (count)
  #define SAFETY_GFX_EXPAND_RGB555(pixels, dest, count, remaining, color) \
      while ((remaining) > 0) {                                           \
          (color)   = *(pixels)++;                                        \
          (dest)[0] = PSX_COLOR_R(color);                                 \
          (color) >>= 5;                                                  \
          (dest)[1] = PSX_COLOR_R(color);                                 \
          (color) >>= 5;                                                  \
          (dest)[2] = PSX_COLOR_R(color);                                 \
          (color) >>= 6;                                                  \
          (dest)[3] = PSX_COLOR_R(color);                                 \
          (color) >>= 5;                                                  \
          (dest)[4] = PSX_COLOR_R(color);                                 \
          (color) >>= 5;                                                  \
          (dest)[5] = PSX_COLOR_R(color);                                 \
          (dest) += 6;                                                    \
          (remaining) -= 6;                                               \
      }
  #define SAFETY_GFX_RETURN_IF_BAD_IMAGE(ptr, w, h) ((void)0)
  #define SAFETY_LZSS_BREAK_IF_FULL(written, count) ((void)0)

  #define SAFETY_LOGO_CD_RETRY_BEGIN()              ((void)0)
  #define SAFETY_LOGO_CD_RETRY_RESET(failures)      ((void)0)
  #define SAFETY_LOGO_CD_RETRY_EXHAUSTED(failures)  (0)
  #define SAFETY_SYS_RUN_LOGO_EXE(path, exec_body) \
      SYS_LoadExe(path);                           \
      exec_body

  #define SAFETY_SCRIPT_REV_PREP(pc, step_count, result)                ((void)0)

  #define SAFETY_SND_RETURN_IF_NO_SEP(voices, count, idx)               ((void)0)

  #define SAFETY_EMI_DISPATCH_RING_STEP(steps, count, idx)              ((Callback)(steps)[(idx)])()
  #define SAFETY_EMI_IF_RING_INDEX_VALID(idx, count, body)              body
  #define SAFETY_EMI_TOC_NOT_NULL(ptr)                                  1
  #define SAFETY_CD_READY_GUARD_SLOT(slot, count, label)                ((void)0)

  #define SAFETY_LEVEL_AT_MAX(current, limit)                           ((current) == (limit))
  #define SAFETY_SAT_ADD_U16(base, delta)                               ((u16)((base) + (delta)))

  #define SAFETY_NOTIFY_ITEM_CLAMPED(category, item_id, current, limit) ((void)0)

  #define SAFETY_AREA_OT_ADD_PRIM(ot_heads, layer, layer_count, prim_expr) \
      CatPrim((ot_heads)[(layer)], (prim_expr));                           \
      (ot_heads)[(layer)] = (OT_TYPE*)(prim_expr)
  #define SAFETY_AREA_DRAW_COUNT_LIMIT(count, cap)                               (count)

  #define SAFETY_UI_PANEL_DISPATCH(funcs, count, idx, dispatch_macro)            dispatch_macro((funcs)[(idx)])

  #define SAFETY_RETURN_IF_AREA_LOAD_NULL(loads, area_id, area_count, out_entry) ((void)0)
  #define SAFETY_RETURN_IF_DISPATCH_ROW_NULL(table, row, row_count, col)         ((void)0)
  #define SAFETY_RETURN_IF_SCENE_ACTOR_INVALID(table, count, record)             ((void)0)

#else

enum {
    SAFETY_RGB555_PAIR_BYTES   = 6,
    SAFETY_LOGO_CD_MAX_RETRIES = 64
};

typedef void (*Safety_VoidAction)(void);
typedef u8 (*Safety_ScriptTestAction)(u8** cursor);

PORT_HELPER static inline u32 Safety_AreaScriptTest(const Safety_ScriptTestAction* table, u32 count, s32 idx,
                                                    u8** cursor_ptr, u32 fallback) {
    if (table == NULL || !InBounds((u32)idx, count) || table[(u32)idx] == NULL) {
        return fallback;
    }
    return (u32)(table[(u32)idx](cursor_ptr) & 0xFFu);
}

PORT_HELPER static inline u8* Safety_EncounterFindZone(const void* const* zones_list, u32 list_count,
                                                       const void* zones_base, u32 zone_count, u32 zone_size,
                                                       s32 area_id, s32 bounds_x, s32 bounds_y) {
    const u8* entry;
    const u8* cursor;
    const u8* zones_start;
    const u8* zones_end;
    s32       x;
    s32       y;
    u32       remaining;
    int       inside_pool;

    if (zones_list == NULL || !InBounds((u32)area_id, list_count) || zone_count == 0u || zone_size < 4u ||
        zone_count > ((size_t)-1) / (size_t)zone_size) {
        return NULL;
    }
    entry = (const u8*)zones_list[(u32)area_id];
    if (entry == NULL) {
        return NULL;
    }
    zones_start = (const u8*)zones_base;
    zones_end   = (zones_start != NULL) ? (zones_start + (size_t)zone_count * (size_t)zone_size) : NULL;
    inside_pool = (zones_start != NULL && entry >= zones_start && entry < zones_end);
    x           = bounds_x & 0xFF;
    y           = bounds_y & 0xFF;
    cursor      = entry + 3;
    remaining   = zone_count;
    while (remaining > 0u) {
        if (inside_pool &&
            (entry < zones_start || entry >= zones_end || (size_t)(zones_end - entry) < (size_t)zone_size)) {
            break;
        }
        if (x >= (s32)entry[0] && y >= (s32)cursor[-2] && (s32)cursor[-1] >= x && (s32)cursor[0] >= y) {
            return (u8*)entry;
        }
        cursor += zone_size;
        entry += zone_size;
        remaining--;
    }
    return NULL;
}

  #define SAFETY_ENCOUNTER_RATE(entry) ((entry) != NULL ? (entry)->rate : 0u)
  #define SAFETY_ENCOUNTER_FIND_ZONE_RETURN(zones_list, list_count, zones_base, zone_count, zone_size, area_id, bx, \
                                            by)                                                                     \
      return Safety_EncounterFindZone((const void* const*)(zones_list), (u32)(list_count), (zones_base),            \
                                      (u32)(zone_count), (u32)(zone_size), (s32)(area_id), (s32)(bx), (s32)(by))

PORT_HELPER static inline u32 Safety_EncounterHolyMantleDouble(u32 total) {
    return (total >= 128u) ? 255u : (total * 2u);
}

  #define SAFETY_ENCOUNTER_HOLY_MANTLE(total)     Safety_EncounterHolyMantleDouble((u32)(total))

PORT_HELPER static inline s8 Safety_ValidateActorSlot(s8 slot, s32 count) {
    return ((s32)slot >= 0 && (s32)slot < count) ? slot : (s8)-1;
}

  #define SAFETY_VALIDATE_ACTOR_SLOT(slot, count) Safety_ValidateActorSlot((s8)(slot), (s32)(count))

PORT_HELPER static inline void Safety_EncounterNudgeCommit(s32 index, s32 count, s32* out_x, s32* out_y, s32 x_val,
                                                           s32 y_val) {
    if (out_x != NULL && out_y != NULL && (u32)index < (u32)count) {
        *out_x = x_val;
        *out_y = y_val;
    }
}

  #define SAFETY_ENCOUNTER_NUDGE_COMMIT(i, count, out_x, out_y, x_val, y_val)                             \
      Safety_EncounterNudgeCommit((s32)(i), (s32)(count), &(out_x), &(out_y), (s32)(x_val), (s32)(y_val))

  #define SAFETY_ENCOUNTER_PARTY_LIMIT(count, max_count) ((u8)MinU32((u32)(count), (u32)(max_count)))

  #define SAFETY_TEXT_RETURN_IF_EMPTY_RUN(count, str) \
      do {                                            \
          if ((str) == NULL || (count) == 0u) {       \
              return (str);                           \
          }                                           \
      } while (0)

  #define SAFETY_TEXT_RETURN_IF_EMPTY_CSTR(str)  \
      do {                                       \
          if ((str) == NULL || *(str) == '\0') { \
              return;                            \
          }                                      \
      } while (0)

PORT_HELPER static inline s32 Safety_TextGlyphOffset(s32 ch, s32 first_char) {
    return (ch >= first_char) ? (ch - first_char) : 0;
}

  #define SAFETY_TEXT_GLYPH_OFFSET(ch, first_char) Safety_TextGlyphOffset((s32)(ch), (s32)(first_char))

  #define SAFETY_TEXT_IF_IN_BOUNDS(idx, limit, body) \
      if (InBounds((u32)(idx), (u32)(limit))) {      \
          body                                       \
      }

  #define SAFETY_IF_NOT_NULL(ptr, body) \
      if ((ptr) != NULL) {              \
          body                          \
      }

  #define SAFETY_TEXT_IF_HAS_NEXT_BYTE(count, body) \
      if (((count) & 0xFFu) > 1u) {                 \
          body                                      \
      }

PORT_HELPER static inline int Safety_MsgNoWaitShouldLoop(u32 flags, u32 mask, u32 state, u32 run_state) {
    return ((flags & mask) != 0u) && (state == run_state);
}

  #define SAFETY_MSG_NO_WAIT_SHOULD_LOOP(flags, mask, state, run_state)                     \
      Safety_MsgNoWaitShouldLoop((u32)(flags), (u32)(mask), (u32)(state), (u32)(run_state))

  #define SAFETY_MSG_RETURN_AFTER_CONFIRM() return
  #define SAFETY_MSG_RETURN_IF_NEG_INDEX(idx) \
      do {                                    \
          if ((s32)(idx) < 0) {               \
              g_UIMessageState.state = 2;     \
              g_UIMessageState.step  = 1;     \
              return;                         \
          }                                   \
      } while (0)

  #define SAFETY_MSG_RETURN_IF_NONE(req, none_val) \
      do {                                         \
          if ((req) == (none_val)) {               \
              g_UIMessageState.state = 2;          \
              g_UIMessageState.step  = 0;          \
              return;                              \
          }                                        \
      } while (0)

  #define SAFETY_AREA_LOAD(loads, area_id) (InBounds((u32)(area_id), (u32)AREA_COUNT) ? (loads)[(u32)(area_id)] : NULL)

  #define SAFETY_AREA_SCRIPT_TEST_OR_FALSE(table, count, idx, cursor_ptr)        \
      Safety_AreaScriptTest((table), (u32)(count), (s32)(idx), (cursor_ptr), 0u)

  #define SAFETY_DEFAULT_STMT(stmt) \
      default:                      \
          stmt;                     \
          break;

  #define SAFETY_SETUP_PLACE_INDEX(member, area_id, idx)                                          \
      do {                                                                                        \
          u32 port_area__ = (u32)(area_id);                                                       \
          if (InBounds(port_area__, (u32)AREA_COUNT) && g_AreaLoads[port_area__] != NULL) {       \
              uptr* port_indices__ = (uptr*)((AreaLoad*)g_AreaLoads[port_area__])->actor_indices; \
              if (port_indices__ != NULL) {                                                       \
                  (member).u.field.index = PSX_PACK_ADDR(port_indices__[(idx)]);                  \
              }                                                                                   \
          }                                                                                       \
      } while (0)

PORT_HELPER static inline void Safety_DispatchStep(void (*step)(void)) {
    if (step != NULL) {
        step();
    }
}

  #define SAFETY_MSG_DISPATCH_AREA_STEP(loads, area_id, area_count, step_id)                                     \
      do {                                                                                                       \
          u32 port_area__ = (u32)(area_id);                                                                      \
          u32 port_step__ = (u32)(step_id);                                                                      \
          if ((uptr)(loads) != 0u && InBounds(port_area__, (u32)(area_count)) && InBounds(port_step__, 0x80u)) { \
              AreaLoad* port_load__ = (AreaLoad*)(loads)[port_area__];                                           \
              if (port_load__ != NULL && port_load__->steps != NULL) {                                           \
                  Safety_DispatchStep(port_load__->steps[port_step__]);                                          \
              }                                                                                                  \
          }                                                                                                      \
      } while (0)

  #define SAFETY_GFX_QUEUE_LIMIT(count, cap)                              ((u8)MinU32((u32)(count), (u32)(cap)))

PORT_HELPER static inline void Safety_ExpandRGB555(const u32* pixels, u8* dest, s32 count) {
    s32 remaining = count;
    s32 i;
    s32 n;
    u32 color;
    u8  unpacked[SAFETY_RGB555_PAIR_BYTES];

    if (pixels == NULL || dest == NULL || remaining <= 0) {
        return;
    }

    while (remaining > 0) {
        color       = *pixels++;
        unpacked[0] = (u8)(color & 0x1Fu);
        color >>= 5;
        unpacked[1] = (u8)(color & 0x1Fu);
        color >>= 5;
        unpacked[2] = (u8)(color & 0x1Fu);
        color >>= 6;
        unpacked[3] = (u8)(color & 0x1Fu);
        color >>= 5;
        unpacked[4] = (u8)(color & 0x1Fu);
        color >>= 5;
        unpacked[5] = (u8)(color & 0x1Fu);
        n           = (remaining < (s32)SAFETY_RGB555_PAIR_BYTES) ? remaining : (s32)SAFETY_RGB555_PAIR_BYTES;
        for (i = 0; i < n; i++) {
            dest[i] = unpacked[i];
        }
        dest += n;
        remaining -= n;
    }
}

  #define SAFETY_GFX_EXPAND_RGB555(pixels, dest, count, remaining, color) Safety_ExpandRGB555((pixels), (dest), (count))

  #define SAFETY_GFX_RETURN_IF_BAD_IMAGE(ptr, w, h)    \
      do {                                             \
          if ((ptr) == NULL || (w) <= 0 || (h) <= 0) { \
              return;                                  \
          }                                            \
      } while (0)

  #define SAFETY_LZSS_BREAK_IF_FULL(written, count) \
      if ((written) >= (count)) {                   \
          break;                                    \
      }

  #if PSX_ABI
    #define SAFETY_LOGO_CD_RETRY_BEGIN()             ((void)0)
    #define SAFETY_LOGO_CD_RETRY_RESET(failures)     ((failures) = 0)
    #define SAFETY_LOGO_CD_RETRY_EXHAUSTED(failures) (0)
  #else
PORT_HELPER static inline u32* Safety_LogoCDRetryCounter(void) {
    static u32 s_retries = 0u;
    return &s_retries;
}

PORT_HELPER static inline void Safety_LogoCDRetryBegin(void) {
    *Safety_LogoCDRetryCounter() = 0u;
}

PORT_HELPER static inline void Safety_LogoCDRetryReset(s32* failures) {
    if (failures == NULL) {
        return;
    }
    *failures = 0;
    *Safety_LogoCDRetryCounter() += 1u;
}

PORT_HELPER static inline int Safety_LogoCDRetryExhausted(s32 failures) {
    return failures != 0 && *Safety_LogoCDRetryCounter() >= (u32)SAFETY_LOGO_CD_MAX_RETRIES;
}

    #define SAFETY_LOGO_CD_RETRY_BEGIN()             Safety_LogoCDRetryBegin()
    #define SAFETY_LOGO_CD_RETRY_RESET(failures)     Safety_LogoCDRetryReset(&(failures))
    #define SAFETY_LOGO_CD_RETRY_EXHAUSTED(failures) Safety_LogoCDRetryExhausted((failures))
  #endif

  #define SAFETY_SYS_RUN_LOGO_EXE(path, exec_body) \
      if (SYS_LoadExe(path) == 0) {                \
          exec_body                                \
      }

PORT_HELPER static inline int Safety_ScriptRevPrep(u16* pc, u8 step_count, u8* result) {
    if (pc == NULL || result == NULL || step_count == 0u) {
        return 0;
    }
    if (*pc < 2u) {
        *pc     = (u16)((u32)step_count * 2u);
        *result = 1u;
    }
    return 1;
}

  #define SAFETY_SCRIPT_REV_PREP(pc, step_count, result)               \
      do {                                                             \
          if (!Safety_ScriptRevPrep(&(pc), (step_count), &(result))) { \
              return (result);                                         \
          }                                                            \
      } while (0)

PORT_HELPER static inline int Safety_SndSlotHasSep(const s8* voices, u32 count, u32 index) {
    return voices != NULL && InBounds(index, count) && voices[index] != (s8)-1;
}

  #define SAFETY_SND_RETURN_IF_NO_SEP(voices, count, idx)                \
      do {                                                               \
          if (!Safety_SndSlotHasSep((voices), (u32)(count), (u32)(idx))) \
              return;                                                    \
      } while (0)

PORT_HELPER static inline void Safety_EmiDispatchRingStep(const uptr* steps, u32 count, u32 index) {
    if (steps != NULL && InBounds(index, count) && steps[index] != 0u) {
        ((Safety_VoidAction)steps[index])();
    }
}

  #define SAFETY_EMI_DISPATCH_RING_STEP(steps, count, idx) Safety_EmiDispatchRingStep((steps), (u32)(count), (u32)(idx))

  #define SAFETY_EMI_IF_RING_INDEX_VALID(idx, count, body) \
      if (InBounds((u32)(idx), (u32)(count))) {            \
          body                                             \
      }

  #define SAFETY_EMI_TOC_NOT_NULL(ptr) ((ptr) != NULL)

  #define SAFETY_CD_READY_GUARD_SLOT(slot, count, label) \
      if (!InBounds((u32)(slot), (u32)(count))) {        \
          goto label;                                    \
      }

  #define SAFETY_LEVEL_AT_MAX(current, limit) ((current) >= (limit))

PORT_HELPER static inline u16 Safety_SatAddU16(u16 base, s32 delta) {
    return (u16)AddSatU32((u32)base, delta, 0xFFFFu);
}

  #define SAFETY_SAT_ADD_U16(base, delta)     Safety_SatAddU16((base), (s32)(delta))

  #define SAFETY_NOTIFY_ITEM_CLAMPED(category, item_id, current, limit)                                       \
      do {                                                                                                    \
          if ((u32)(current) < (u32)(limit)) {                                                                \
              (void)HOOK_EVENT(HOOK_ITEM_GAINED, (category), (item_id), (u8)((u32)(limit) - (u32)(current))); \
          }                                                                                                   \
      } while (0)

  #define SAFETY_AREA_OT_ADD_PRIM(ot_heads, layer, layer_count, prim_expr)            \
      do {                                                                            \
          u32 port_layer__ = (u32)(layer);                                            \
          if ((uptr)(ot_heads) != 0u && InBounds(port_layer__, (u32)(layer_count))) { \
              void* port_prim__ = (prim_expr);                                        \
              if (port_prim__ != NULL) {                                              \
                  CatPrim((ot_heads)[port_layer__], port_prim__);                     \
                  (ot_heads)[port_layer__] = (OT_TYPE*)port_prim__;                   \
              }                                                                       \
          }                                                                           \
      } while (0)

  #define SAFETY_AREA_DRAW_COUNT_LIMIT(count, cap) ((s32)MinU32((u32)(count), (u32)(cap)))

PORT_HELPER static inline int Safety_UiPanelSlotValid(Safety_VoidAction* funcs, u32 count, u32 index) {
    return funcs != NULL && InBounds(index, count) && funcs[index] != NULL;
}

  #define SAFETY_UI_PANEL_DISPATCH(funcs, count, idx, dispatch_macro)            \
      do {                                                                       \
          u32 port_panel_slot__ = (u32)(idx);                                    \
          if (Safety_UiPanelSlotValid((funcs), (u32)(count), port_panel_slot__)) \
              dispatch_macro((funcs)[port_panel_slot__]);                        \
      } while (0)

  #define SAFETY_RETURN_IF_AREA_LOAD_NULL(loads, area_id, area_count, out_entry)     \
      do {                                                                           \
          u32 port_area_id__ = (u32)(area_id);                                       \
          if ((uptr)(loads) == 0u || !InBounds(port_area_id__, (u32)(area_count))) { \
              return;                                                                \
          }                                                                          \
          (out_entry) = (AreaLoad*)(loads)[port_area_id__];                          \
          if ((out_entry) == NULL) {                                                 \
              return;                                                                \
          }                                                                          \
      } while (0)

  #define SAFETY_RETURN_IF_DISPATCH_ROW_NULL(table, row, row_count, col)                                         \
      do {                                                                                                       \
          u32 port_row__ = (u32)(row);                                                                           \
          u32 port_col__ = (u32)(col);                                                                           \
          if ((uptr)(table) == 0u || !InBounds(port_row__, (u32)(row_count)) || !InBounds(port_col__, 0x100u) || \
              (table)[port_row__] == NULL || (table)[port_row__][port_col__] == NULL) {                          \
              return;                                                                                            \
          }                                                                                                      \
      } while (0)

  #define SAFETY_RETURN_IF_SCENE_ACTOR_INVALID(table, count, record)                                               \
      do {                                                                                                         \
          if ((record) == NULL || (uptr)(table) == 0u || !InBounds((u32)(record)->callback_index, (u32)(count)) || \
              (table)[(u32)(record)->callback_index] == NULL) {                                                    \
              return;                                                                                              \
          }                                                                                                        \
      } while (0)

#endif

#endif /* HOOKS_SAFETY_H */
