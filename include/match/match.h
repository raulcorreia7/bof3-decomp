#ifndef MATCH_MATCH_H
#define MATCH_MATCH_H

#include "types.h"

/*
 * Build mode switch:
 *   TARGET_PSX = 1  retail PS1 MIPS GCC 2.7.2 matching build (default in CMakeLists.txt)
 *   TARGET_PSX = 0  native PC/host C build (default when neither TARGET_PSX nor MATCHING is set)
 *
 * Legacy -DMATCHING / -DMATCHING=1 / -DMATCHING=0 flags remain supported.
 */
#ifndef TARGET_PSX
#if defined(MATCHING) && MATCHING
#define TARGET_PSX 1
#else
#define TARGET_PSX 0
#endif
#endif

#ifndef MATCHING
#define MATCHING TARGET_PSX
#endif

/* 1 where hand-written MIPS assembly links directly; 0 where the C model builds (non-PSX or draft builds). */
#ifndef USE_ASM
#if TARGET_PSX && !defined(NON_MATCHING)
#define USE_ASM 1
#else
#define USE_ASM 0
#endif
#endif

/* Enable retail-UB guards automatically outside the PS1 matching build. */
#if !TARGET_PSX && !defined(AVOID_UB)
#define AVOID_UB 1
#endif

/*
 * Fake-match helpers, `FAKE_*`. Prefer idiomatic C that naturally matches;
 * reach for a helper only when compiler behavior prevents a clean match. Every
 * use gets an adjacent `FAKE:` note with the reason and the best pure-C score.
 * An original-game bug keeps a nearby comment that says so.
 *
 * In escalating order:
 *   1. correct types and signedness (types.h);
 *   2. recover original control-flow/source shape;
 *   3. adjust temporary lifetimes and declaration order;
 *   4. correct casts and expression grouping;
 *   5. match compiler/version/flags per translation unit (build description);
 *   6. FAKE_VOLATILE and FAKE_VOLATILE_PTR when it affects required codegen;
 *   7. FAKE_BARRIER, FAKE_ORDER_FENCE, FAKE_STACK_PADS;
 *   8. FAKE_REG, FAKE_OPAQUE, FAKE_USE, FAKE_CLOBBER;
 *   9. inline ASM as the final escape hatch.
 *
 * The whole vocabulary is gated by TARGET_PSX: live in the canonical PS1
 * matching build, inert when TARGET_PSX=0. These are not status markers; see
 * the status markers (`MATCH`, `NON_MATCHING`) below.
 */
#if defined(TARGET_PSX) && TARGET_PSX
/* Barrier that constrains scheduling and reloads. */
#define FAKE_BARRIER()                __asm__ __volatile__("" : : : "memory")

/*
 * Last-resort local allocator constraint. After the clean-C ladder and
 * a search over source rewrites, use once only for an allocator or entry-register
 * residual that the disassembly diff shows; retain only with an independent review and a live exact match.
 * Direct numeric pins still need explicit user approval. reg is a GCC MIPS
 * name. Legacy pins using numeric "$N" register spellings remain direct
 * declarations until their compiler syntax is separately verified.
 */
#define FAKE_REG(type, name, reg)     register type name asm(reg)

/* Force one access to go through a volatile pointer when codegen depends on
 * the reload, without declaring a volatile object or local. */
#define FAKE_VOLATILE_PTR(type, expr) (volatile type*)(expr)

/* Volatile access to an existing object. */
#define FAKE_VOLATILE(type, x)        (*FAKE_VOLATILE_PTR(type, &(x)))

/* Register-level operand constraints. FAKE_OPAQUE hides x's value from the
 * optimizer (it may have changed), so the compiler keeps x in a register;
 * FAKE_USE forces x live in a register at this point. */
#define FAKE_OPAQUE(x)                __asm__ __volatile__("" : "=r"(x) : "0"(x))
#define FAKE_USE(x)                   __asm__ __volatile__("" : : "r"(x))

#else
#define FAKE_BARRIER()
#define FAKE_REG(type, name, reg)     type name
#define FAKE_VOLATILE_PTR(type, expr) (type*)(expr)
#define FAKE_VOLATILE(type, x)        (*(type*)&(x))
#define FAKE_OPAQUE(x)
#define FAKE_USE(x)
#endif

/* Call fn as retail did, without its prototype: arguments get only the default promotions. */
#define FAKE_NO_PROTO(fn)        ((void (*)())(fn))

/* Retail frame bytes that no statement, struct, array, spilled argument or
 * local type explains: n unused objects of type, declared the same in every mode
 * (the size only matters when matching). A declaration:
 * place it with the other locals at block start. First try a brace-initialised
 * union local for each fixed-point argument of a call (`Coord x = {value};`):
 * its constructor leaves an 8-byte slot (docs/matching.md, tactics). */
#define FAKE_STACK_PADS(type, n) type stack_pad[n]

/*
 * Register-clobber barriers for MIPS delay-slot ordering.
 *
 * These constrain caller-register scheduling for a C-generated instruction,
 * including jal/branch delay-slot placement and fixed-address reload ordering.
 * They do not emit or select an opcode; use them only after the disassembly diff
 * shows the required register and placement. `reg` is a GCC MIPS register name: FAKE_CLOBBER("a1").
 */
#if defined(__GNUC__) && defined(TARGET_PSX) && TARGET_PSX
#define FAKE_CLOBBER(reg) __asm__ __volatile__("" : : : reg)
#else
#define FAKE_CLOBBER(reg)
#endif

/* An empty boundary: splits the schedule at this point without holding any statement. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_ORDER_FENCE() \
    do {                   \
    } while (0)
#else
#define FAKE_ORDER_FENCE() ((void)0)
#endif

/*
 * Declaration switches. A unit that needs a global declared with another type than
 * the shared header gives it defines one of these before its first include; the
 * header then declares that global the other way. Each one stands for a view the
 * retail code takes of the global, and each is a matching workaround like the rest
 * of the FAKE_ family, so a new one is added here and in the header that tests it.
 *
 *   FAKE_DECL_SELF_VOLATILE                     psx/mem.h        g_Self read after every store
 *   FAKE_DECL_GAME_AREA_ID_VOLATILE             slus/data.h      g_GameAreaId read in place as volatile
 *   FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE slus/data.h      the pending palette flag read as volatile
 *   FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE       slus/data.h      the scroll target read as volatile
 *   FAKE_DECL_GAME_REQUEST_FLAGS_VOLATILE       menu/gameui.h    the request flags read as volatile
 *   FAKE_DECL_START08_TIMER_VOLATILE            start_08.h       the start-menu timer byte polled as volatile
 *   FAKE_DECL_START08_PENDING_CURSOR_VOLATILE   start_08.h       the start-menu pending party cursor polled as volatile
 */

/*
 * Unmatched code/data inclusion for C source. `ASM_DIR` is the image's one asm folder, passed as
 * `-DASM_DIR="build/asm/<target>"` (or its `hand` subfolder for authored assembly).
 */
#if defined(TARGET_PSX) && TARGET_PSX && !defined(M2CTX)
#ifndef ASM_DIR
#error "INCLUDE_ASM needs -DASM_DIR=\"build/asm/<target>\" from the build"
#endif
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)                                \
    __asm__(".section .text\n"                           \
            "    .set noat\n"                            \
            "    .set noreorder\n"                       \
            "    .include \"" ASM_DIR "/" #NAME ".s\"\n" \
            "    .set reorder\n"                         \
            "    .set at\n")
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(NAME)                             \
    __asm__(".section .rodata\n"                         \
            "    .include \"" ASM_DIR "/" #NAME ".s\"\n" \
            ".section .text")
#endif
#else
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(NAME)
#endif
#endif

/*
 * Status markers. They expand to nothing and tag the construct for readers and
 * the build; they are not FAKE_* helpers and never need a `FAKE:` note.
 *
 *   MATCH         this C is the original: it compiles to the retail bytes.
 *   NON_MATCHING  a C draft under `#ifdef NON_MATCHING`; the split assembly in
 *                 the `#else` builds until the draft matches.
 *
 * Hand-written assembly functions (every function in `asm/<target>/hand/`) link
 * their assembly under `#if USE_ASM` and place their equivalent C model in the
 * `#else` branch as a plain C definition without a status marker.
 *
 * Every other lifted function carries exactly one status marker inline at the start
 * of its own definition line (`MATCH void func_...`), so tree state is
 * greppable. No definition is exempt: a PsyQ stub such as `__main` carries
 * MATCH, and only a `static inline` helper in a header goes without.
 * `INCLUDE_ASM` lines take no marker. `tools/check_markers.py` enforces the rule.
 *
 * The draft build passes `-DNON_MATCHING`; the markers then expand to nothing
 * so the draft definition compiles. Without the flag the branch is skipped,
 * which keeps the INCLUDE_ASM as the build path.
 */
#ifndef MATCH
#define MATCH
#endif

/* Record packing: the retail compiler packs the odd-offset rows of a record; a compiler without the GNU attribute gets plain C. */
#ifdef __GNUC__
#define PACKED __attribute__((packed))
#else
#define PACKED
#endif

/* Explicit alignment: the retail compiler aligns byte globals and tables (e.g. D_801E31F0, s_CampMenuState) to n bytes; a compiler without the GNU attribute gets plain C. */
#ifdef __GNUC__
#define ALIGNED(n) __attribute__((aligned(n)))
#else
#define ALIGNED(n)
#endif

#ifdef NON_MATCHING
#undef NON_MATCHING
#define NON_MATCHING
#endif

/* The menu cue bytes of func_80151C00 as scalars (slus.h holds their array form): retail addresses the scalar form differently. */
#if defined(TARGET_PSX) && TARGET_PSX
extern s8 D_801490BA_byte __asm__("D_801490BA");
extern u8 D_801490BB_byte __asm__("D_801490BB");
#else
#define D_801490BA_byte (*(s8*)&D_801490BA)
#define D_801490BB_byte (*(u8*)&D_801490BB)
#endif

/* Const qualifier omitted in matching builds so callers that drop const keep retail bytes
 * (e.g. g_CharSlot in slus/data.h), while non-matching builds see the true const definition. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_CONST_OMIT
#else
#define FAKE_CONST_OMIT const
#endif

/* Parameter list omitted in matching builds so GCC 2.7.2 passes narrow arguments unnarrowed
 * (e.g. UI_WindowDrawBoxOutline in area135_14.h), while non-matching builds keep the full prototype. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_OMIT_PROTO(params) ()
#else
#define FAKE_OMIT_PROTO(params) params
#endif

/* Block-scope view of a global whose retail callers redeclare it with conflicting signedness
 * in the same unit (e.g. D_80148656 in start_08.h): matching builds emit the block-scope
 * extern; non-matching builds shadow a typedef and cast through the single u8 declaration. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_EXTERN_VIEW_DECL(type, sym, view_tag) typedef type view_tag
#define FAKE_EXTERN_VIEW(type, sym, view_tag)      extern type sym
#define FAKE_VIEW_REF(sym, view_tag)               sym
#else
#define FAKE_EXTERN_VIEW_DECL(type, sym, view_tag) \
    extern type  sym;                              \
    typedef type view_tag
#define FAKE_EXTERN_VIEW(type, sym, view_tag) typedef type view_tag
#define FAKE_VIEW_REF(sym, view_tag)          (*(view_tag*)&(sym))
#endif

/* Call a zero-argument function with an extra argument in matching builds to pin the
 * argument's register before the call (e.g. func_801B6470 in menu_start.c), while
 * non-matching builds call fn() directly without an undefined function-pointer cast. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_CALL_EXTRA_ARG(fn, ret, arg_type, arg) (((ret (*)(arg_type))(void*)(fn))(arg))
#else
#define FAKE_CALL_EXTRA_ARG(fn, ret, arg_type, arg) ((void)(arg), (fn)())
#endif

/* Uninitialised local whose retail value comes from an entry register (e.g. Scene_RunFrame in scena14):
 * matching builds leave it uninitialised; non-matching builds zero-initialise it. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_UNINIT(type, name) type name
#else
#define FAKE_UNINIT(type, name) type name = 0
#endif

/* Select between a retail PS1 matching expression (e.g. cross-global BSS offset arithmetic)
 * and its portable C equivalent accessing the named global directly. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_PSX_EXPR(psx_expr, portable_expr) (psx_expr)
#else
#define FAKE_PSX_EXPR(psx_expr, portable_expr) (portable_expr)
#endif

/* Overlapping BSS alias declaration: under TARGET_PSX=1 the linker binds the alias symbol
 * to the retail address of its parent struct field; under TARGET_PSX=0 the alias is a macro
 * targeting the parent field and this suppresses the redundant extern without expanding the macro. */
#if defined(TARGET_PSX) && TARGET_PSX
#define FAKE_ALIAS_DECL(decl) extern decl
#else
#define FAKE_ALIAS_DECL(decl)     struct decomp_alias_decl

/* Overlapping BSS aliases resolved to their canonical parent struct fields under TARGET_PSX=0. */
/* g_GameArea (0x80143F00) */
#define g_GameAreaId              (g_GameArea.area_id)
#define g_GameRequestFlags        (g_GameArea.request_flags)
#define g_GameCellType            (g_GameArea.cell_type)
#define g_GameLastAreaId          (g_GameArea.last_area_id)
#define g_GameEntryMode           (g_GameArea.entry_mode)
#define g_GamePrevSelection       (g_GameArea.prev_selection)

/* g_AreaEncounterPlacement (0x80143F24) */
#define g_EncounterOriginX        (g_AreaEncounterPlacement.origin.x.fixed)
#define g_EncounterOriginY        (g_AreaEncounterPlacement.origin.y.fixed)

/* g_PartyPos (0x80143F7C) */
#define g_PartyX                  (g_PartyPos.x.fixed)
#define g_PartyY                  (g_PartyPos.y.fixed)

/* g_SaveData (0x801448D8) */
#define g_SaveAreaId              (g_SaveData.area_id)
#define g_SaveEntryFacing         (g_SaveData.entry_facing)
#define g_SaveEntryX              (g_SaveData.entry_x)
#define g_SaveEntryY              (g_SaveData.entry_y)
#define g_SceneEventFlags         (g_SaveData.scene_event_flags)
#define g_PartyMenuFlags          (g_SaveData.party.menu_flags)
#define g_PartyFieldOrder         (g_SaveData.party.order[0])
#define g_PartyBattleOrder        (g_SaveData.party.order[1])
#define g_LearnedAbilities        (g_SaveData.learned_abilities)
#define g_IdentifiedEnemies       (g_SaveData.identified_enemies)
#define g_EmiLoadedCharacterIndex (g_SaveData.emi_loaded_character_index)
#define g_BattleCount             (g_SaveData.battle_count)
#define D_8014546C                (g_SaveData.ability_stock)

/* g_Game (0x80145E90) */
#define g_BattlePartyBattlers     (g_Game.members)
#define g_GameState               (g_Game.current)
#define g_PartySize               (g_Game.party_size)
#define g_GameFlags               (g_Game.flags)
#define g_AreaWalkFlags           (g_Game.walk_flags)

/* g_Battle (0x801462E0) */
#define g_BattleMode              (g_Battle.phase.mode)
#define g_BattleStep              (g_Battle.phase.step)
#define g_BattleSubStep           (g_Battle.phase.sub_step)
#define g_BattleState             (g_Battle.flags)
#define g_BattleOutcome           (g_Battle.outcome)
#define g_BattleActiveActor       (g_Battle.active_actor)
#define g_BattleTargetSelector    (g_Battle.target_selector)

/* g_EmiStream (0x80146450) */
#define g_EmiStartSector          (g_EmiStream.start_sector)
#define g_EmiBytesLeft            (g_EmiStream.bytes_left)
#define g_EmiLoadArg              (g_EmiStream.load_arg)
#define g_EmiFirstWord            (g_EmiStream.first_word)
#define g_EmiEntryType            (g_EmiStream.entry_type)
#define g_EmiRingBase             (g_EmiStream.ring_base)
#define g_EmiRequestedSlotId      (g_EmiStream.requested_slot)
#define g_EmiStep                 (g_EmiStream.step)
#define g_EmiUploadBytesLeft      (g_EmiStream.upload_bytes_left)
#define D_80146478                (g_EmiStream.upload_cursor)
#define g_EmiReadStatus           (g_EmiStream.read_status)
#define g_EmiNextSlot             (g_EmiStream.next_slot)
#define g_EmiUploadBank           (g_EmiStream.upload_bank)
#define g_EmiEntryBank            (g_EmiStream.entry_bank)
#define D_80146484                (g_EmiStream.vab_slot)
#define D_80146485                (g_EmiStream.source_index)
#define D_80146486                (g_EmiStream.unk_36)
#define g_EmiRingIndex            (g_EmiStream.ring_index)
#define g_EmiRingSlot             (g_EmiStream.ring_slot)
#define g_CDState                 (g_EmiStream.cd_state)
#define D_8014648B                (g_EmiStream.pause_flags)
#define g_CDSyncStatus            (g_EmiStream.cd_sync_status)
#define g_EmiSyncResult           (g_EmiStream.sync_result)

/* g_SndXA (0x8014680C) */
#define g_SndXAStartSector        (g_SndXA.start_sector)
#define g_SndXAStreamId           (g_SndXA.stream_id)
#define g_SndXAWaitFrames         (g_SndXA.wait_frames)
#define g_SndXAStateFrame         (g_SndXA.state_frame)
#define g_SndXARetryCount         (g_SndXA.retry_count)
#define g_SndXACDResult           (g_SndXA.cd_result)
#define g_SndXAStopRequested      (g_SndXA.stop_requested)
#define g_EmiServiceState         (g_SndXA.emi_service_state)
#define g_SndXASyncResult         (g_SndXA.sync_result)
#define g_SndCDVolume             (g_SndXA.cd_volume)
#define g_SndXAFilterFile         (g_SndXA.filter_file)
#define g_SndXAFilterChannel      (g_SndXA.filter_channel)
#define g_SndCDMix                (g_SndXA.cd_mix)

/* g_AreaCamera (0x801492D8) */
#define g_AreaCameraAngle         (g_AreaCamera.angle)
#define g_CameraMatrix            (g_AreaCamera.matrix)
#define g_AreaScrollTargetX       (g_AreaCamera.scroll_x.fixed)
#define g_AreaScrollTargetCoordX  (g_AreaCamera.scroll_x)
#define g_AreaScrollTargetY       (g_AreaCamera.scroll_y.fixed)
#define g_AreaScrollTargetCoordY  (g_AreaCamera.scroll_y)
#define g_AreaCameraX             (g_AreaCamera.x)
#define g_AreaCameraY             (g_AreaCamera.y)
#define g_AreaCameraHeight        (g_AreaCamera.height)

/* g_AreaMap (0x8014931C) */
#define g_AreaCellCodes           (g_AreaMap.cell_codes)
#define g_AreaTileOriginX         (g_AreaMap.tile_origin_x)
#define g_AreaTileOriginY         (g_AreaMap.tile_origin_y)
#define g_AreaGridColCursor       (g_AreaMap.grid_column)
#define g_AreaGridRowCursor       (g_AreaMap.grid_row)

/* Scratchpad g_Self alias in battle_15 */
#define g_BattleWorkCell          SP_REF(uptr, 0x44u)
#endif

/* Native host runtime hooks (e.g. SYS_Main/SYS_StartLogo in boot.c, EMI_LoadToRam in emi.c):
 * compiled out in matching PS1 builds (TARGET_PSX=1); a native host build (TARGET_PSX=0)
 * may override any of these macros before including match.h (like PSX_ADDR in psx/mem.h). */
#if defined(TARGET_PSX) && TARGET_PSX
#define DECOMP_ON_FRAME_BOUNDARY()                      ((void)0)
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
#define DECOMP_PLAY_LOGO_MOVIE()                        (0)
#else
#ifndef DECOMP_ON_FRAME_BOUNDARY
#define DECOMP_ON_FRAME_BOUNDARY() ((void)0)
#endif
#ifndef DECOMP_EMI_LOAD_ENTRY
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) ((void)(load_arg), (void)(first_word), (void)(sz), 0)
#endif
#ifndef DECOMP_PLAY_LOGO_MOVIE
#define DECOMP_PLAY_LOGO_MOVIE() (0)
#endif
#endif

#endif /* MATCH_MATCH_H */
