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
 * greppable. `tools/check_markers.py` enforces the rule.
 */
#ifndef MATCH
#define MATCH
#endif

/* Record packing and alignment: GCC/Clang use __attribute__; MSVC uses __pragma(pack(...)) and __declspec(align(n)).
 * PACKED_BEGIN / PACKED_ATTR / PACKED_END pack structs on both GCC/Clang and MSVC.
 * ALIGNED(n) stays suffix for PS1 data-section alignment; use ALIGNED_PREFIX(n) for MSVC-safe prefix alignment. */
#if defined(__GNUC__) || defined(__clang__)
#define PACKED __attribute__((packed))
#define PACKED_BEGIN
#define PACKED_ATTR __attribute__((packed))
#define PACKED_END
#define ALIGNED(n)        __attribute__((aligned(n)))
#define ALIGNED_PREFIX(n) __attribute__((aligned(n)))
#elif defined(_MSC_VER)
#define PACKED
#define PACKED_BEGIN __pragma(pack(push, 1))
#define PACKED_ATTR
#define PACKED_END __pragma(pack(pop))
#define ALIGNED(n)
#define ALIGNED_PREFIX(n) __declspec(align(n))
#else
#define PACKED
#define PACKED_BEGIN
#define PACKED_ATTR
#define PACKED_END
#define ALIGNED(n)
#define ALIGNED_PREFIX(n)
#endif

/* Call fn as retail did, without its prototype: arguments get only the default promotions. */
#define FAKE_NO_PROTO(fn) ((void (*)())(fn))

/*
 * Declaration switches. A unit that needs a global declared with another type than
 * the shared header gives it defines one of these before its first include; the
 * header then declares that global the other way.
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
 * Unified PS1 matching vs native host seam.
 *
 * Fake-match helpers (`FAKE_*`) are live in the canonical PS1 matching build
 * (TARGET_PSX=1) and inert in native host builds (TARGET_PSX=0). Every use gets
 * an adjacent `FAKE:` note with the reason and the best pure-C score.
 *
 * Native host runtime hooks (`DECOMP_*`) are compiled out in matching PS1 builds;
 * a native host build may override any of them before including match.h.
 */
#if defined(TARGET_PSX) && TARGET_PSX

/* Barrier that constrains scheduling and reloads. */
#define FAKE_BARRIER()                __asm__ __volatile__("" : : : "memory")

/* Last-resort local allocator constraint (`reg` is a GCC MIPS register name). */
#define FAKE_REG(type, name, reg)     register type name asm(reg)

/* Retail frame bytes that no statement, struct, array, spilled argument or
 * local type explains: n unused objects of type in matching builds, inert on host. */
#define FAKE_STACK_PADS(type, n)      type stack_pad[n]

/* Force one access through a volatile pointer without declaring a volatile object. */
#define FAKE_VOLATILE_PTR(type, expr) (volatile type*)(expr)
#define FAKE_VOLATILE(type, x)        (*FAKE_VOLATILE_PTR(type, &(x)))

/* Register-level operand constraints. */
#define FAKE_OPAQUE(x)                __asm__ __volatile__("" : "=r"(x) : "0"(x))
#define FAKE_USE(x)                   __asm__ __volatile__("" : : "r"(x))

/* Register-clobber barrier for MIPS delay-slot ordering. */
#ifdef __GNUC__
#define FAKE_CLOBBER(reg) __asm__ __volatile__("" : : : reg)
#else
#define FAKE_CLOBBER(reg)
#endif

/* An empty boundary: splits the schedule at this point without holding any statement. */
#define FAKE_ORDER_FENCE() \
    do {                   \
    } while (0)

/* Target-specific code seams: FAKE(x) expands only in matching PS1 builds; PORT(x) expands only in native host builds. */
#define FAKE(x) x
#define PORT(x)

/* Unmatched/hand-written assembly inclusion for C source. */
#if !defined(M2CTX)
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
#else
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)
#endif
#endif

/* The menu cue bytes of UI_MessageChoiceBob as scalars (slus.h holds their array form). */
extern s8 D_801490BA_byte __asm__("D_801490BA");
extern u8 D_801490BB_byte __asm__("D_801490BB");

/* Parameter list omitted in matching builds so GCC 2.7.2 passes narrow arguments unnarrowed. */
#define FAKE_OMIT_PROTO(params)                         ()

/* Block-scope view of a global whose retail callers redeclare it with conflicting signedness. */
#define FAKE_EXTERN_VIEW_DECL(type, sym, view_tag)      typedef type view_tag
#define FAKE_EXTERN_VIEW(type, sym, view_tag)           extern type sym
#define FAKE_VIEW_REF(sym, view_tag)                    sym

/* Call a function with an extra argument in matching builds to pin a register before the call. */
#define FAKE_CALL_EXTRA_ARG(fn, ret, arg_type, arg)     (((ret (*)(arg_type))(void*)(fn))(arg))
#define FAKE_CALL_EXTRA_ARG2(fn, ret, t1, a1, t2, a2)   (((ret (*)(t1, t2))(void*)(fn))((a1), (a2)))

/* Overlapping BSS alias declaration: linker binds the alias symbol to its retail address. */
#define FAKE_ALIAS_DECL(decl)                           extern decl
#define SCRATCH_PAD_WORD3                               (*(s32*)&D_1F80000C)

/* A handler-table cell (GuestCallback, types.h) and the call through it. On the PS1 the cell is the function pointer
 * itself, so GUEST_CELL converts the function to it and CALL_GUEST is the plain call. GUEST_CELL_AS and CALL_GUEST_AS
 * do the same for a GUEST_CELL_OF(type) cell. */
#define GUEST_CELL(function)                            ((GuestCallback)(function))
#define CALL_GUEST(cell)                                (cell)
#define GUEST_CELL_AS(type, function)                   ((type)(function))
#define CALL_GUEST_AS(type, cell)                       (cell)

/* Native host runtime hooks: compiled out in matching PS1 builds. */
#define DECOMP_ON_FRAME_BOUNDARY()                      ((void)0)
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
#define DECOMP_PLAY_LOGO_MOVIE()                        (0)
#define DECOMP_SCRIPT_ROUTE_WAIT(ticks)                 (ticks)
#define DECOMP_AREA_LOAD_REF(id, sym)                   ((void*)&(sym))
#define DECOMP_WORLD_MAP_REF(id, sym)                   (&(sym))
#define DECOMP_WIDESCREEN_EXTRA_COLS()                  (0)
#define DECOMP_WS_FULLSCREEN_X()                        (0)
#define DECOMP_WS_FULLSCREEN_W()                        (SCREEN_WIDTH)
#define DECOMP_WS_FULLSCREEN_RIGHT()                    (SCREEN_WIDTH)
#define DECOMP_WS_RING_INSET(inset)                     (inset)
#define DECOMP_WS_CELL_CULL_X(sx)                       ((u16)((sx) + 0x32) >= 0x1A5U)
#define DECOMP_WS_SPRITE_CULL(actor, sx, sy)                            \
    do {                                                                \
        if ((u16)((sx) + 0x40) > 0x1C0 || (u16)((sy) + 0x40) > 0x170) { \
            (actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;              \
            return;                                                     \
        }                                                               \
        (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                 \
    } while (0)
#define DECOMP_WS_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)                                          \
    if ((((pad_r) + SCREEN_WIDTH) < (x)) || ((x) < -(s32)(pad_l)) || (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || \
        ((s16)(sy) < -(s32)(pad_t))) {                                                                          \
        SELF(Actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                      \
        return;                                                                                                 \
    }                                                                                                           \
    (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN
#define DECOMP_WS_EXPAND_TILE(tile)    ((void)0)
#define DECOMP_WS_CLOUD_START()        (0)
#define DECOMP_WS_LEFT_IF(cond, val)   (val)
#define DECOMP_WS_RIGHT_IF(cond, val)  (val)

/* Fixed-base PS1 match accessors for resident BSS fields whose symbol form shifts GCC 2.7.2 codegen. */
#define PARTY_STATE_PTR                MEM_PTR(volatile PartyState, PARTY_STATE_BASE)
#define PARTY_MENU_FLAGS()             (PARTY_STATE_PTR->menu_flags)
#define PARTY_FIELD_ORDER(i)           (PARTY_STATE_PTR->field_order[i])
#define PARTY_BATTLE_ORDER(i)          (PARTY_STATE_PTR->battle_order[i])
#define PARTY_FAIRY_EVENT_BASE()       ((u8*)PARTY_STATE_PTR)
#define PARTY_FAIRY_EVENT_COUNTER(ptr) ((ptr)[0x54F3])
#define PARTY_LEADER_FACING_LIVE()     MEM(u8, 0x80145E98u)

#else /* !TARGET_PSX (native host build) */

#define FAKE_BARRIER()
#define FAKE_REG(type, name, reg)     type name
#define FAKE_STACK_PADS(type, n)      struct decomp_stack_pad
#define FAKE_VOLATILE_PTR(type, expr) (type*)(expr)
#define FAKE_VOLATILE(type, x)        (*(type*)&(x))
#define FAKE_OPAQUE(x)
#define FAKE_USE(x)
#define FAKE_CLOBBER(reg)
#define FAKE_ORDER_FENCE() ((void)0)
#define FAKE(x)
#define PORT(x) x

#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)
#endif

#define D_801490BA_byte         (g_UIMessageState.dx)
#define D_801490BB_byte         (*(u8*)&g_UIMessageState.dy)

#define FAKE_OMIT_PROTO(params) params

#define FAKE_EXTERN_VIEW_DECL(type, sym, view_tag) \
    extern type  sym;                              \
    typedef type view_tag
#define FAKE_EXTERN_VIEW(type, sym, view_tag)         typedef type view_tag
#define FAKE_VIEW_REF(sym, view_tag)                  (*(view_tag*)&(sym))

#define FAKE_CALL_EXTRA_ARG(fn, ret, arg_type, arg)   ((void)(arg), (fn)())
#define FAKE_CALL_EXTRA_ARG2(fn, ret, t1, a1, t2, a2) ((void)(a2), (fn)(a1))

#define FAKE_ALIAS_DECL(decl)                         struct decomp_alias_decl

/* Overlapping BSS aliases resolved to their canonical parent struct fields under TARGET_PSX=0. */
/* g_GameArea */
#define g_GameAreaId                                  (g_GameArea.area_id)
#define g_GameRequestFlags                            (g_GameArea.request_flags)
#define g_GameCellType                                (g_GameArea.cell_type)
#define g_GameLastAreaId                              (g_GameArea.last_area_id)
#define g_GameLastCellType                            (g_GameArea.last_cell_type)
#define g_GameLastX                                   (g_GameArea.last_x)
#define g_GameLastY                                   (g_GameArea.last_y)
#define g_GameEntryAreaId                             (g_GameArea.request_area_id)
#define g_GameEntryPosX                               (g_GameArea.request_x)
#define g_GameEntryPosY                               (g_GameArea.request_y)
#define g_GameEntryFacing                             (g_GameArea.request_facing)
#define g_GameRequestType                             (g_GameArea.request_type)
#define g_GameEntryMode                               (g_GameArea.entry_mode)
#define g_GamePrevSelection                           (g_GameArea.prev_selection)

/* g_AreaEncounterPlacement */
#define g_EncounterOriginX                            (g_AreaEncounterPlacement.origin.x.fixed)
#define g_EncounterOriginY                            (g_AreaEncounterPlacement.origin.y.fixed)

/* g_ScrollActor / g_PartyPos */
#define g_AreaScrollMode                              (g_ScrollActor.base.header.mode)
#define g_AreaScrollStep                              (g_ScrollActor.base.header.step)
#define g_PartyPos                                    (g_ScrollActor.base.pos)
#define g_PartyX                                      (g_ScrollActor.base.pos.x.fixed)
#define g_PartyY                                      (g_ScrollActor.base.pos.y.fixed)
#define g_ScrollHeight                                (g_ScrollActor.base.pos.z.part.integer)

/* g_SaveData */
#define g_SceneEventMode                              (g_SaveData.scene_event.mode)
#define g_SceneEventState                             (g_SaveData.scene_event)
#define g_SceneEventStep                              (g_SaveData.scene_event.step)
#define g_SceneEventSelection                         (g_SaveData.scene_event.selection)
#define g_SaveAreaId                                  (g_SaveData.area_id)
#define g_SaveEntryFacing                             (g_SaveData.entry_facing)
#define g_SaveEntryX                                  (g_SaveData.entry_x)
#define g_SaveEntryY                                  (g_SaveData.entry_y)
#define g_SndMono                                     (g_SaveData.snd_mono)
#define g_WindowStyle                                 (g_SaveData.window_style)
#define g_Characters                                  (g_SaveData.characters)
#define g_Scenario2Flags                              (g_SaveData.scene_flag_rows[2])
#define g_SceneEventFlags                             (g_SaveData.scene_event_flags)
#define g_PartyOrders                                 (g_SaveData.party.order)
#define g_PartyFieldOrder                             (g_SaveData.party.order[0])
#define g_PartyBattleOrder                            (g_SaveData.party.order[1])
#define g_LearnedAbilities                            (g_SaveData.learned_abilities)
#define g_PlayClock                                   (g_SaveData.play_clock)
#define g_EmiLoadedCharacterIndex                     (g_SaveData.emi_loaded_character_index)
#define g_SndBGMId                                    (g_SaveData.snd_bgm_id)
#define g_FairyJobs                                   (g_SaveData.fairy_jobs)
#define g_FairyRooms                                  (&g_SaveData.fairy_rooms[0][0])

/* g_Game */
#define g_BattlePartyBattlers                         (g_Game.members)
#define g_GameState                                   (g_Game.current)
#define g_PartySize                                   (g_Game.party_size)
#define g_GameFlags                                   (g_Game.flags)
#define g_AreaWalkFlags                               (g_Game.walk_flags)
#define D_8014626C                                    (g_Game.indicator)
#define D_8014626D                                    (g_Game.indicator.header.mode)

/* g_Battle */
#define g_BattleMode                                  (g_Battle.phase.mode)
#define g_BattleStep                                  (g_Battle.phase.step)
#define g_BattleSubStep                               (g_Battle.phase.sub_step)
#define g_BattleState                                 (g_Battle.flags)
#define g_BattleOutcome                               (g_Battle.outcome)
#define g_BattleActiveActor                           (g_Battle.active_actor)
#define g_BattleTargetSelector                        (g_Battle.target_selector)

/* g_EmiStream */
#define g_EmiStartSector                              (g_EmiStream.start_sector)
#define g_EmiBytesLeft                                (g_EmiStream.bytes_left)
#define g_EmiLoadArg                                  (g_EmiStream.load_arg)
#define g_EmiFirstWord                                (g_EmiStream.first_word)
#define g_EmiEntryType                                (g_EmiStream.entry_type)
#define g_EmiRingBase                                 (g_EmiStream.ring_base)
#define g_EmiRequestedSlotId                          (g_EmiStream.requested_slot)
#define g_EmiStep                                     (g_EmiStream.step)
#define D_80146478                                    (g_EmiStream.upload_cursor)
#define g_EmiReadStatus                               (g_EmiStream.read_status)
#define g_EmiNextSlot                                 (g_EmiStream.next_slot)
#define g_EmiEntryBank                                (g_EmiStream.entry_bank)
#define D_80146484                                    (g_EmiStream.vab_slot)
#define D_80146485                                    (g_EmiStream.source_index)
#define D_80146486                                    (g_EmiStream.vab_upload_busy)
#define g_EmiRingIndex                                (g_EmiStream.ring_index)
#define g_EmiRingSlot                                 (g_EmiStream.ring_slot)
#define g_EmiRingStates                               (g_EmiStream.ring_states)
#define g_EmiSlotSectors                              (g_EmiStream.slot_sectors)

/* g_AreaCamera */
#define g_AreaCameraAngle                             (g_AreaCamera.angle)
#define g_AreaPreviousCameraAngle                     (g_AreaCamera.previous_angle)
#define g_CameraMatrix                                (g_AreaCamera.matrix)
#define g_AreaScrollTargetX                           (g_AreaCamera.scroll_x.fixed)
#define g_AreaScrollTargetCoordX                      (g_AreaCamera.scroll_x)
#define g_AreaTargetCellX                             (g_AreaCamera.scroll_x.part.integer)
#define g_AreaScrollTargetY                           (g_AreaCamera.scroll_y.fixed)
#define g_AreaScrollTargetCoordY                      (g_AreaCamera.scroll_y)
#define g_AreaTargetCellY                             (g_AreaCamera.scroll_y.part.integer)
#define g_AreaCameraX                                 (g_AreaCamera.x)
#define g_AreaCameraY                                 (g_AreaCamera.y)
#define g_AreaCameraHeight                            (g_AreaCamera.height)

/* g_AreaMap */
#define g_AreaCellCodes                               (g_AreaMap.cell_codes)
#define g_AreaTileOriginX                             (g_AreaMap.tile_origin_x)
#define g_AreaTileOriginY                             (g_AreaMap.tile_origin_y)
#define g_AreaGridColCursor                           (g_AreaMap.grid_column)
#define g_AreaGridRowCursor                           (g_AreaMap.grid_row)

/* Alias rows of config/symbols that name a field of their owner (`field`). */
/* g_Battle */
#define g_BattleActionId                              (g_Battle.action_id)
#define g_BattleActionType_nv                         (g_Battle.action_type)
#define g_BattleActiveBattler                         (g_Battle.active_battler)
#define g_BattleActiveBattler_nv                      (g_Battle.active_battler)
#define g_BattleBossFlags                             (g_Battle.boss_flags)
#define g_BattleChooseEndingHook                      (g_Battle.choose_ending_hook)
#define g_BattleLivingPartyCount                      (g_Battle.living_party_count)
#define g_BattlePartyCount                            (g_Battle.party_count)
#define g_BattleResult                                (g_Battle.outcome.result)
#define g_BattleSelectedActor                         (g_Battle.selected_actor)
#define g_BattleSelection                             (g_Battle.selection)
#define g_BattleTarget                                (g_Battle.target)
#define g_BattleTarget_nv                             (g_Battle.target)
#define g_BattleUIState                               (g_Battle.ui_mode)
#define g_BattleUIStep                                (g_Battle.ui_step)
#define g_BattleUIStep_nv                             (g_Battle.ui_step)

/* g_Game */
#define g_BattlePartyOrder                            (g_Game.battle_order)

/* g_ScratchPad */
#define g_ScratchPad                                  (*MEM_PTR(ScratchPad, SCRATCH_PAD))
#define g_PartyStage                                  (g_ScratchPad.cells.bytes)
#define g_ScratchPadHalves                            (g_ScratchPad.cells.halves[0])
#define g_ScratchPadWords                             ((s32*)&g_ScratchPad)
#define g_ScratchPadWord1                             (g_ScratchPad.cells.words[1])
#define g_ScratchPadWord2                             (g_ScratchPad.cells.words[2])
#define g_ScratchPadVectors                           (g_ScratchPad.vectors)
#define g_ScratchPadVectorHalves                      (&g_ScratchPad.vectors[0].vx)

/* g_BundleOpcodes / g_FacingStepOffsets / g_BGMTracks / g_CharSlot */
#define g_BundleRecordOpcodes                         (g_BundleOpcodes + 3)
#define g_FacingStepY                                 (&g_FacingStepOffsets[0].y)
#define g_SelectionSepSlots                           (&g_BGMTracks[0].sep_slot)
#define g_SelectionSequences                          (&g_BGMTracks[0].sequence)
#define g_CharSlotView                                (g_CharSlot)
#define g_SndMono_nv                                  (g_SaveData.snd_mono)
#define g_SceneEventStep_u8                           (&g_SaveData.scene_event.step)
#define g_PartyActors                                 (&g_Actors[30])
#define g_AreaFocus                                   (g_Actors[30].pos)
#define g_ScriptVarsWord                              (*(u32_alias*)g_ScriptVars)
#define g_AreaCameraOffsetZHalf                       (*(u16_alias*)&g_AreaCameraOffsetZ)
#define g_EmiBankLinks                                ((volatile EMIAudioLink*)&g_EmiBanks[0].vab_header)
#define g_SndXAEndSector                              (g_SndXA.end_sector)
#define g_SndXACurrentSector                          (g_SndXA.current_sector)
#define g_SndBank4Header                              (g_SndBankHeaders[4])
#define g_SndBank5Header                              (g_SndBankHeaders[5])
#define g_SndBank6Header                              (g_SndBankHeaders[6])
#define g_SndBank4Sequence                            (g_SndBankSequences[4])
#define g_SndBank5Sequence                            (g_SndBankSequences[5])
#define g_SndBank6Sequence                            (g_SndBankSequences[6])
#define g_PartyCursor                                 (*(s8*)&g_InoculationState[0])
#define g_BattleEventSlotBytes                        ((u8*)g_BattleEventSlots)
#define g_CameraAngleStepValue                        (D_801481E8.z)
#define g_CameraAngleStepDelta                        (D_801481F8.z)

/* g_SysThreads */
#define g_GameEntryStateWord                          LOWU(g_SysThreads[0].tail.game_entry.state)
#define g_GameEntrySubstate                           (g_SysThreads[0].tail.game_entry.substate)
#define g_GameMode                                    (g_SysThreads[0].tail.game_entry.state)
#define g_GameRequest                                 (g_SysThreads[0].tail.game_entry.request)
#define g_UIModeLocal                                 (g_SysThreads[2].tail.screen_effect.mode)
#define g_UITitleTimer                                (g_SysThreads[1].tail.title_screen.timer)
#define g_UITitleBannerScroll                         (g_SysThreads[1].tail.title_screen.banner_scroll)
#define g_UITitleBannerAlpha                          (g_SysThreads[1].tail.title_screen.banner_alpha)
#define g_UITitleChoicePhase                          (g_SysThreads[1].tail.title_screen.popup.bytes.choice_phase)
#define g_UITitleFadePhase                            (g_SysThreads[1].tail.title_screen.popup.bytes.fade_phase)
#define g_UITitleInputGate                            (g_SysThreads[1].tail.title_screen.popup.bytes.input_gate)
#define g_UITitlePrimaryAlpha                         (g_SysThreads[1].tail.title_screen.primary_alpha)
#define g_UITitleSecondaryAlpha                       (g_SysThreads[1].tail.title_screen.secondary_alpha)
#define g_UITitleState                                (g_SysThreads[1].tail.title_screen.state)
#define g_UIWindowEffectBusy                          (g_SysThreads[2].state)

/* g_UIMessageState */
#define g_UIMessageChoice                             (g_UIMessageState.window.selection_index)
#define g_UIMessageChoiceMode                         (g_UIMessageState.choice_mode)
#define g_UIMessageChoiceStep                         (g_UIMessageState.choice_step)
#define g_UIMessageChoiceTimer                        (g_UIMessageState.choice_timer)
#define g_UIMessageRequest                            (g_UIMessageState.request)
#define g_UIMessageScript                             (g_UIMessageState.entry)
#define g_UIMessageStateTimer                         (&g_UIMessageState.count)
#define g_UIMessageStep                               (g_UIMessageState.step)
#define g_UIMessageWindow                             (g_UIMessageState.window)
#define g_UIPanelPlacement                            (g_UIMessageState.panel_placement)
#define g_UIWindowChannel                             (g_UIMessageState.flags)

/* g_UIPanelTasks */
#define g_BattleChoicePhase                           (g_UIPanelTasks[16].state)
#define g_BattleEquipSlot                             (g_UIPanelTasks[18].v.vars[2])
#define g_BattleListCursor                            (g_UIPanelTasks[17].v.vars[3])
#define g_BattleMessageState                          (g_UIPanelTasks[4].state)
#define g_BattlePanelMode                             (g_UIPanelTasks[18].state)
#define g_BattleTargetCursorCol                       (g_UIPanelTasks[18].u.addr.unk_10)
#define g_StartPanels                                 (&g_UIPanelTasks[11])
#define g_StartSkillLatch                             ((u8*)&g_UIPanelTasks[19])
#define g_StartSkillWindow                            ((u8*)&g_UIPanelTasks[16].v)

/* Scratchpad g_Self alias in battle_15 */
#define g_BattleWorkCell                              (*(uptr_alias*)&g_Self)

/* Address-named interior aliases resolved to their canonical resident struct fields. */
/* g_Actors */
#define D_80147A8C                                    (g_Actors[30].pos.x.fixed)
#define D_80147A8E                                    (g_Actors[30].pos.x.part.integer)
/* g_Battle */
#define D_801462E7                                    (g_Battle.cursor.gene.column)
#define D_801462E8                                    (g_Battle.flags)
#define D_801462EC                                    (g_Battle.scroll_dir)
#define D_801463B2                                    (g_Battle.level)
#define D_801463B4                                    (g_Battle.level_shown)
#define D_801463BA                                    (g_Battle.preemptive_turn_active)
#define D_801463C2                                    (g_Battle.pending_slot_flags)
#define D_801463D0                                    (g_Battle.round)
#define D_801463DA                                    (g_Battle.wake_cure_flags)
/* g_Game */
#define D_80145EC4                                    (g_Game.members[0].pos.x.fixed)
#define D_80145EC8                                    (g_Game.members[0].pos.y.fixed)
#define D_80145F00                                    (g_Game.members[0].speed)
#define D_80145F04                                    ((u8*)&g_Game.members[0].chr)
#define D_80145FBC                                    (g_Game.members[0].status.stat_multipliers[0])
#define D_80146110                                    (g_Game.members[2].header.flags)
#define D_80146256                                    (g_Game.action_cooldown)
#define D_80146258                                    (g_Game.flags)
#define D_8014625C                                    (g_Game.input)
#define D_80146260                                    (g_Game.gather.active)
#define D_80146261                                    (g_Game.gather.mode)
#define D_80146262                                    (g_Game.gather.member_index)
#define D_80146264                                    (g_Game.gather.origin_x.part.fraction)
#define D_80146266                                    (g_Game.gather.origin_x.part.integer)
#define D_80146268                                    (g_Game.gather.origin_y.part.fraction)
#define D_8014626A                                    (g_Game.gather.origin_y.part.integer)
/* g_ScratchPad */
#define D_1F800002                                    (g_ScratchPad.cells.halves[1])
#define D_1F800004                                    (g_ScratchPad.cells.halves[2])
#define D_1F800008                                    (g_ScratchPad.cells.halves[4])
#define D_1F80000A                                    (g_ScratchPad.cells.halves[5])
#define D_1F80000C                                    (g_ScratchPad.cells.halves[6])
#define D_1F80000E                                    (*(u16_alias*)&g_ScratchPad.cells.halves[7])
#define D_1F800010                                    (*(s8_cursor_alias*)&g_ScratchPad.area_load_record)
#define SCRATCH_PAD_WORD3                             (g_ScratchPad.cells.words[3])
#define D_1F800016                                    (g_ScratchPad.vectors[0].vy)
#define D_1F800018                                    (g_ScratchPad.vectors[0].vz)
#define D_1F80001C                                    (g_ScratchPad.vectors[1])
#define D_1F800034                                    (g_ScratchPad.screen)
#define D_1F800038                                    (g_ScratchPad.screen[2])
#define D_1F80003A                                    (g_ScratchPad.screen[3])

/* Fixed PS1 low-RAM arena refs (routed through PSX_ADDR via MEM/MEM_PTR). */
#define g_TextArenaOffsets                            (MEM_PTR(u16, PSX_ARENA_TEXT))
#define D_80010004                                    (MEM(s32, PSX_ARENA_TEXT + 0x04u))
#define D_80010008                                    (MEM(u16, PSX_ARENA_TEXT + 0x08u))
#ifndef D_800327A0
#define D_800327A0 (MEM_PTR(EMIDecodeContext, PSX_ARENA_AREA_HEIGHT + 0x7A0u))
#endif
#define D_80033A08                     (MEM_PTR(u16, PSX_ARENA_PALETTE + 0x208u))
#define D_80033C00                     (MEM_PTR(u16, PSX_ARENA_PALETTE + 0x400u))
#define D_80036C00                     (MEM_PTR(u16, PSX_ARENA_PALETTE + 0x3400u))
#define D_80037C00                     (MEM_PTR(u16, PSX_ARENA_PALETTE_WORK + 0x400u))
#define g_BattleEffectPalette          (MEM_PTR(u16, PSX_ARENA_PALETTE_WORK + 0x3400u))
#define D_800396C0                     (MEM_PTR(u16, PSX_ARENA_PALETTE_WORK + 0x1EC0u))
#define D_800396C6                     (MEM(u16, PSX_ARENA_PALETTE_WORK + 0x1EC6u))
#define D_800396FE                     (MEM(s16, PSX_ARENA_PALETTE_WORK + 0x1EFEu))
#define D_800E3800                     (MEM(u8, PSX_ARENA_SCENES))
#define g_BattleEnemyEvents            (MEM(u8, PSX_ARENA_ENCOUNTER + 0x7Cu))
#define D_800E4800                     (MEM(s16, PSX_ARENA_AREA_WORK))
#define D_800E4A00                     (MEM(DVECTOR, PSX_ARENA_AREA_WORK + 0x200u))
#define g_RingScreenPoints             (MEM_PTR(DVECTOR, PSX_ARENA_AREA_WORK + 0x204u))
#define D_800E4B3E                     (MEM(u16, PSX_ARENA_AREA_WORK + 0x33Eu))
#define D_800E4C1E                     (MEM(u16, PSX_ARENA_AREA_WORK + 0x41Eu))
#define D_800E4C24                     (MEM_PTR(Scena07BurstBuffer, PSX_ARENA_AREA_WORK + 0x424u))
#define D_800E4D40                     (MEM(s8, PSX_ARENA_AREA_WORK + 0x540u))
#define D_800E4D42                     (MEM(s16, PSX_ARENA_AREA_WORK + 0x542u))
#define D_800E5500                     (MEM(u16, PSX_ARENA_AREA_WORK + 0xD00u))
#define D_800E5502                     (MEM(u8, PSX_ARENA_AREA_WORK + 0xD02u))
#define D_800E81D8                     (MEM(s32, PSX_ARENA_AREA_WORK + 0x39D8u))
#define D_800E81DC                     (MEM(s32, PSX_ARENA_AREA_WORK + 0x39DCu))
#define D_800E81E0                     (MEM(s32, PSX_ARENA_AREA_WORK + 0x39E0u))
#define g_AreaMapBundle                (*MEM_PTR(AreaMapBundle, PSX_ARENA_MAP_BUNDLE))
#define g_AreaMapHeightOffset          (g_AreaMapBundle.height_offset)
/* g_SpawnedActors */
#define D_8014403D                     (g_SpawnedActors[1].header.mode)
#define D_80144125                     (g_SpawnedActors[3].header.mode)
#define D_80144154                     (g_SpawnedActors[3].screen_y)
#define D_80144199                     (g_SpawnedActors[4].header.mode)
#define D_8014419E                     (g_SpawnedActors[4].area_slot)
#define D_8014420D                     (g_SpawnedActors[5].header.mode)
#define D_80144216                     (g_SpawnedActors[5].counter)
#define D_8014421C                     (g_SpawnedActors[5].selection)
#define D_801442AC                     (g_SpawnedActors[6].script_section)
#define D_801442BE                     (g_SpawnedActors[6].pos.z.part.integer)
/* g_UIMessageState */
#define D_801490C8                     (g_UIMessageState.window.cue_counter)
#define D_801490CA                     (g_UIMessageState.window.cue_timer)
/* g_UIPanelTasks */
#define g_Commu04ItemPanel             (*(MenuChoicePanel*)&g_UIPanelTasks[0])
#define D_80148332                     ((BattlePanel*)&g_UIPanelTasks[0].mode)
#define D_80148334                     (g_UIPanelTasks[0].pos.vx)
#define D_80148336                     (g_UIPanelTasks[0].pos.vy)
#define D_8014833A                     ((BattleOwner*)&g_UIPanelTasks[0].v.vars[2])
#define D_80148340                     (g_UIPanelTasks[0].u.addr.unk_10)
#define D_80148355                     (g_UIPanelTasks[1].panel)
#define D_80148356                     (g_UIPanelTasks[1].mode)
#define D_80148357                     (g_UIPanelTasks[1].state)
#define D_80148358                     (g_UIPanelTasks[1].pos.vx)
#define D_8014835A                     (g_UIPanelTasks[1].pos.vy)
#define D_8014835C                     (g_UIPanelTasks[1].v.vars[0])
#define D_8014835E                     (g_UIPanelTasks[1].v.vars[2])
#define D_8014835F                     (g_UIPanelTasks[1].v.vars[3])
#define D_80148360                     (g_UIPanelTasks[1].v.vars[4])
#define D_80148361                     (g_UIPanelTasks[1].flags)
#define D_80148364                     (g_UIPanelTasks[1].u.addr.unk_10)
#define D_80148378                     (&g_UIPanelTasks[2].active)
#define D_80148379                     (g_UIPanelTasks[2].panel)
#define D_8014837A                     (g_UIPanelTasks[2].mode)
#define D_8014837B                     (g_UIPanelTasks[2].state)
#define D_8014837C                     (g_UIPanelTasks[2].pos.vx)
#define D_8014837E                     (g_UIPanelTasks[2].pos.vy)
#define D_80148382                     (g_UIPanelTasks[2].v.vars[2])
#define D_80148383                     (g_UIPanelTasks[2].v.vars[3])
#define D_80148388                     (g_UIPanelTasks[2].u.addr.unk_10)
#define D_8014839C                     (g_UIPanelTasks[3].active)
#define D_8014839D                     (g_UIPanelTasks[3].panel)
#define D_8014839E                     (g_UIPanelTasks[3].mode)
#define D_8014839F                     (g_UIPanelTasks[3].state)
#define D_801483A0                     (g_UIPanelTasks[3].pos.vx)
#define D_801483A2                     (g_UIPanelTasks[3].pos.vy)
#define D_801483A6                     (g_UIPanelTasks[3].v.vars[2])
#define D_801483A7                     (g_UIPanelTasks[3].v.vars[3])
#define D_801483A8                     (g_UIPanelTasks[3].v.vars[4])
#define D_801483A9                     (g_UIPanelTasks[3].flags)
#define D_801483AC                     (g_UIPanelTasks[3].u.addr.unk_10)
#define D_801483C0                     (g_UIPanelTasks[4].active)
#define D_801483C4                     (g_UIPanelTasks[4].pos.vx)
#define D_801483C6                     (g_UIPanelTasks[4].pos.vy)
#define D_801483CA                     (g_UIPanelTasks[4].v.vars[2])
#define D_801483CB                     (g_UIPanelTasks[4].v.vars[3])
#define D_801483CD                     (g_UIPanelTasks[4].flags)
#define D_801483EF                     (g_UIPanelTasks[5].v.vars[3])
#define D_8014842D                     (g_UIPanelTasks[7].panel)
#define D_8014842E                     (g_UIPanelTasks[7].mode)
#define D_8014842F                     (g_UIPanelTasks[7].state)
#define D_80148430                     (g_UIPanelTasks[7].pos.vx)
#define D_80148432                     (g_UIPanelTasks[7].pos.vy)
#define D_80148434                     (g_UIPanelTasks[7].v.vars[0])
#define D_80148435                     (g_UIPanelTasks[7].v.vars[1])
#define D_80148436                     (g_UIPanelTasks[7].v.vars[2])
#define D_80148437                     (g_UIPanelTasks[7].v.vars[3])
#define D_80148438                     (g_UIPanelTasks[7].v.vars[4])
#define D_80148439                     (g_UIPanelTasks[7].flags)
#define D_8014843C                     (g_UIPanelTasks[7].u.addr.unk_10)
#define D_8014843E                     (g_UIPanelTasks[7].u.addr.unk_12)
#define D_80148454                     (g_UIPanelTasks[8].pos.vx)
#define D_80148456                     (g_UIPanelTasks[8].pos.vy)
#define D_80148470                     (g_UIPanelTasks[8].item_table)
#define D_80148475                     (g_UIPanelTasks[9].panel)
#define D_8014847F                     (g_UIPanelTasks[9].v.vars[3])
#define D_80148480                     (*(s8*)&g_UIPanelTasks[9].v.vars[4])
#define D_80148494                     (g_UIPanelTasks[9].item_table)
#define D_80148499                     (g_UIPanelTasks[10].panel)
#define D_8014849A                     (g_UIPanelTasks[10].mode)
#define D_8014849B                     (g_UIPanelTasks[10].state)
#define D_801484C0                     (g_UIPanelTasks[11].pos.vx)
#define D_801484C2                     (g_UIPanelTasks[11].pos.vy)
#define D_801484CC                     (g_UIPanelTasks[11].u.addr.unk_10)
#define D_801484E4                     (g_UIPanelTasks[12].pos.vx)
#define D_801484E6                     (g_UIPanelTasks[12].pos.vy)
#define D_801484EA                     (g_UIPanelTasks[12].v.vars[2])
#define D_801484EB                     (g_UIPanelTasks[12].v.vars[3])
#define D_80148500                     (g_UIPanelTasks[12].item_table)
#define D_80148504                     (*(MenuChoicePanel*)&g_UIPanelTasks[13])
#define D_80148508                     (g_UIPanelTasks[13].pos.vx)
#define D_8014850E                     (g_UIPanelTasks[13].v.vars[2])
#define D_80148510                     (g_UIPanelTasks[13].v.vars[4])
#define D_80148524                     (g_UIPanelTasks[13].item_table)
#define D_80148532                     (g_UIPanelTasks[14].v.vars[2])
#define D_80148533                     (g_UIPanelTasks[14].v.vars[3])
#define D_8014854C                     (g_UIPanelTasks[15].active)
#define g_BattleChoicePanel            (*(BattleChoicePanel*)&g_UIPanelTasks[16])
#define D_80148574                     (g_UIPanelTasks[16].pos.vx)
#define D_80148576                     (g_UIPanelTasks[16].pos.vy)
#define D_80148578                     (g_UIPanelTasks[16].v.vars[0])
#define D_80148579                     (g_UIPanelTasks[16].v.vars[1])
#define D_8014857A                     (g_UIPanelTasks[16].v.vars[2])
#define D_8014857B                     (g_UIPanelTasks[16].v.vars[3])
#define D_8014857C                     (g_UIPanelTasks[16].v.vars[4])
#define D_8014857D                     (g_UIPanelTasks[16].flags)
#define D_80148580                     (g_UIPanelTasks[16].u.addr.unk_10)
#define D_80148594                     (g_UIPanelTasks[17].active)
#define D_80148597                     (g_UIPanelTasks[17].state)
#define D_80148598                     (g_UIPanelTasks[17].pos.vx)
#define D_8014859A                     (g_UIPanelTasks[17].pos.vy)
#define D_801485B8                     (g_UIPanelTasks[18].active)
#define D_801485B9                     (g_UIPanelTasks[18].panel)
#define D_801485BA                     (g_UIPanelTasks[18].mode)
#define D_801485BC                     (g_UIPanelTasks[18].pos.vx)
#define D_801485BE                     (g_UIPanelTasks[18].pos.vy)
#define D_801485CA                     (g_UIPanelTasks[18].u.addr.unk_12)
#define D_801485D8                     (g_UIPanelTasks[18].item_table)
#define D_801485DC                     (g_UIPanelTasks[19].active)
#define D_801485E0                     (g_UIPanelTasks[19].pos.vx)
#define D_801485E2                     (g_UIPanelTasks[19].pos.vy)
#define D_801485E7                     (g_UIPanelTasks[19].v.vars[3])
#define D_801485EC                     (g_UIPanelTasks[19].u.addr.unk_10)
#define D_801485EE                     (g_UIPanelTasks[19].u.addr.unk_12)
#define D_80148600                     (g_UIPanelTasks[20].active)
#define D_80148601                     (g_UIPanelTasks[20].panel)
#define D_80148602                     (g_UIPanelTasks[20].mode)
#define D_8014860A                     (g_UIPanelTasks[20].v.vars[2])
#define D_8014860B                     (g_UIPanelTasks[20].v.vars[3])
#define D_80148624                     (g_UIPanelTasks[21].active)
#define D_80148625                     (g_UIPanelTasks[21].panel)
#define D_80148626                     (g_UIPanelTasks[21].mode)
#define D_80148627                     (g_UIPanelTasks[21].state)
#define D_80148628                     (g_UIPanelTasks[21].pos.vx)
#define D_8014862A                     (*(u16_alias*)&g_UIPanelTasks[21].pos.vy)
#define D_8014862E                     (g_UIPanelTasks[21].v.vars[2])
#define D_8014862F                     (g_UIPanelTasks[21].v.vars[3])
#define D_80148644                     (g_UIPanelTasks[21].item_table)

/* g_SaveData and remaining SLUS interior aliases */
#define D_80143F16                     (((s16_alias*)&g_GameArea.request_x)[1])
#define D_80143F1A                     (((s16_alias*)&g_GameArea.request_y)[1])
#define D_80143F2A                     (((s16_alias*)&g_AreaEncounterPlacement.origin.y)[1])
#define D_801448D8                     (*(u8*)&g_SaveData)
#define D_801448E8                     (g_SaveData.unk_10[0])
#define D_801448E9                     (g_SaveData.unk_10[1])
#define D_801448EA                     ((s8*)&g_SaveData.scene_step)
#define D_801448F0                     (*(s16_alias*)&g_SaveData.unk_18[0])
#define D_80144908                     (g_SaveData.stashed_party_ids)
#define D_8014490B                     (g_SaveData.unk_33)
#define D_80144954                     (g_SaveData.bgm_muted)
#define D_80144955                     (g_SaveData.battle_panel_off)
#define D_80144967                     (g_SaveData.unk_7F[0x10])
#define D_80144DE4                     (g_SaveData.characters[7].name)
#define D_80144E5E                     (*(s8*)&g_SaveData.characters[7].abilities.skill[0])
#define D_80144E90                     (g_SaveData.scene_flag_rows[1])
#define D_80144EA0                     (g_SaveData.scene_flag_rows[3])
#define D_80144EA1                     (g_SaveData.scene_flag_rows[3][1])
#define D_80144EA2                     (g_SaveData.scene_flag_rows[3][2])
#define D_80144EA8                     (g_SaveData.scene_flag_rows[4])
#define D_80144EA9                     (g_SaveData.scene_flag_rows[4][1])
#define D_80144EB8                     (g_SaveData.scene_flag_rows[6])
#define D_80144EC0                     (g_SaveData.scene_flag_rows[7][0])
#define D_80144EC8                     (g_SaveData.scene_flag_rows[8])
#define D_80144ED0                     (g_SaveData.scene_flag_rows[9])
#define D_80144ED8                     (*(s32_alias*)g_SaveData.scene_flag_rows[10])
#define D_80144EF0                     (g_SaveData.scene_flag_rows[13])
#define D_80144F54                     (g_SaveData.desert.clock)
#define D_80144F56                     (g_SaveData.desert.days)
#define D_80144F5B                     (g_SaveData.party.order[0][1])
#define D_80144F5C                     (g_SaveData.party.order[0][2])
#define D_80144F5E                     (g_SaveData.party.order[1][1])
#define D_80144F5F                     (g_SaveData.party.order[1][2])
#define D_80144F60                     (g_SaveData.encountered_enemies)
#define D_80144F94                     (g_SaveData.learned_abilities[5])
#define D_80144FC4                     (g_SaveData.search_spot_flags)
#define D_80144FF9                     (g_SaveData.fish_best_catch[21])
#define D_80145004                     (g_SaveData.chest_flags)
#define D_80145025                     (g_SaveData.game_flags)
#define D_80145030                     (g_SaveData.total_zenny_earned)
#define D_80145034                     (g_SaveData.chests_opened)
#define D_80145038                     (g_SaveData.search_spots_found)
#define D_8014503C                     (g_SaveData.fishing_sessions)
#define D_801454EC                     (g_SaveData.fishing_rank)
#define D_801454F2                     (g_SaveData.world_banner_state)
#define D_801454F3                     (g_SaveData.unk_C1B)
#define D_801454FD                     (g_SaveData.battle_item_category)
#define D_801454FE                     (g_SaveData.battle_item_page)
#define D_801454FF                     (g_SaveData.battle_item_cursor)
#define g_BattleTargetRows             ((BattleSlot*)g_SaveData.battle_target_rows)
#define D_80145518                     ((BattleSlot*)g_SaveData.gene_combos)
#define D_8014551B                     (g_SaveData.gene_combos[3])
#define D_8014554C                     (g_SaveData.masters_met)
#define D_8014554F                     (g_SaveData.masters_apprenticed)
#define D_80145594                     (g_SaveData.input_masks)
#define D_801455A8                     (g_SaveData.fairy_group_timers[0])
#define D_801455AC                     (g_SaveData.fairy_group_timers[1])
#define D_801455B0                     (g_SaveData.fairy_group_timers[2])
#define D_801455B4                     (g_SaveData.fairy_group_timers[3])
#define D_801455B8                     (g_SaveData.fairy_group_timers[4])
#define D_801455BC                     (g_SaveData.fairy_group_timers[5])
#define D_801455C0                     (g_SaveData.unk_CE8)
#define D_801455C2                     (g_SaveData.fairy_count)
#define D_801455C3                     (g_SaveData.fairy_job_progress)
#define D_801455C4                     (g_SaveData.fairy_culture)
#define D_801455C5                     (g_SaveData.fairy_job_sum)
#define D_801455C6                     (g_SaveData.fairy_job_target)
#define D_801455C7                     (g_SaveData.fairy_return_armed)
#define D_801457A9                     (&g_SaveData.fairy_rooms[0][1])
#define D_801457AA                     (&g_SaveData.fairy_rooms[0][2])
#define D_801457AB                     (&g_SaveData.fairy_rooms[0][3])
#define D_801457AC                     (*(s32_alias*)&g_SaveData.fairy_rooms[1][0])
#define D_801457E8                     ((u8(*)[5])g_SaveData.unk_F10)
#define D_801457EC                     (*(s32_alias*)g_SaveData.fairy_names[0])
#define D_801459E8                     (*(uptr_alias*)&g_GfxOTHeads[6])
#define D_80145A7C                     (D_80145A54[20])
#define D_80145AE5                     (g_UITextFormatBuffer[0x11])
#define D_80145E91                     (&g_Game.members[0].header.mode)
#define D_80145E92                     (&g_Game.members[0].header.step)
#define D_80145E93                     (&g_Game.members[0].sub.sub_step)
#define D_80145E94                     (&g_Game.members[0].pick.vars)
#define D_80145E9B                     (g_Game.members[0].param.vars)
#define D_80145EED                     (&g_Game.members[0].tint.rgb.r)
#define D_80145F1A                     (&g_Game.members[0].chr.ap)
#define D_80145FB4                     ((volatile BattlePlayerDamageStatus*)&g_Game.members[0].u.turn.damage_flags)
#define D_80145FB8                     LOHU(g_Game.members[0].u.turn.action_flags)
#define D_8014600E                     (*(u16_alias*)&g_Game.members[1].pos.z.part.integer)
#define D_801462F6                     (g_Battle.command_order)
#define D_80146322                     (g_Battle.turn_cursor)
#define D_801463B8                     (&g_Battle.gene_ap_cost)
#define D_80146818                     (g_SndXA.stream_status)
#define D_80146889                     (&g_Actors[0].header.mode)
#define D_801468A4                     ((FishingSelectionState*)&g_Actors[0].args[1])
#define D_801468BC                     ((u8*)&g_Actors[0].pos)
#define D_801468E4                     (&g_Actors[0].tint.rgb.flags)
#define D_80146920                     (g_Actors[1])
#define D_80146954                     (g_Actors[1].pos)
#define D_80147B26                     (&g_Actors[31].pos.x.part.integer)
#define D_80147B28                     (*(u32_alias*)&g_Actors[31].pos.y.fixed)
#define D_80147B5C                     (*(u32_alias*)&g_Actors[31].angle.z)
#define D_8014682F                     (g_SndXA.play_status)
#define D_80146832                     (g_SndXA.seek_done)
#define D_80146865                     (g_ScriptVars[1])
#define D_80146866                     (g_ScriptVars[2])
#define D_80146867                     (g_ScriptVars[3])
#define D_80146871                     (g_ScenarioState.flags_01)
#define D_80146872                     (g_ScenarioState.mode)
#define D_80146873                     (g_ScenarioState.staged_actor_slot)
#define D_80146876                     (&g_ScenarioState.timer)
#define D_801481DA                     (*(u16_alias*)&D_801481D8.vy)
#define D_801481DC                     (*(u16_alias*)&D_801481D8.vz)
#define D_80148650                     (g_MenuStep.step)
#define D_80148651                     (g_MenuStep.sub_step)
#define D_80148652                     (g_MenuStep.state)
#define D_80148654                     (g_ConfigSelect[0])
#define D_80148655                     (g_ConfigSelect[1])
#define D_80148658                     (*(s8*)&g_InoculationState[2])
#define D_80148659                     (g_InoculationState[3])
#define D_8014865A                     (g_InoculationState[4])
#define D_8014865B                     (g_InoculationState[5])
#define D_8014865C                     (*(s8*)&g_InoculationState[6])
#define D_8014865D                     (g_InoculationState[7])
#define D_80148669                     (D_80148668[1])
#define D_8014866A                     (D_80148668[2])
#define D_8014871C                     (g_SndBankSE[1])
#define D_80148798                     (g_SndBankSE[2])
#define D_80148814                     (g_SndBankSE[3])
#define D_80148890                     (g_SndBankSE[4])
#define D_8014890C                     (g_SndBankSE[5])
#define D_80148988                     (g_SndBankSE[6])
#define D_801490B8                     (&g_UIMessageState.phase)
#define D_801490BA                     (&g_UIMessageState.dx)
#define D_801490BB                     ((u8*)&g_UIMessageState.dy)
#define D_801490CF                     (g_UIMessageState.choice_row_y)
#define D_801490E0                     (*(s8*)&g_TextVariables[0][8])
#define D_801490E4                     (&g_TextVariables[0][12])
#define D_801490F8                     (g_TextVariables[1])
#define D_80149104                     (g_TextVariables[1][12])
#define D_80149118                     ((char*)g_TextVariables[2])
#define D_80149298                     (g_TextVariables[14])
#define D_801492B8                     (g_TextVariables[15][0])
#define D_801492DA                     (g_AreaCamera.angle.vy)
#define D_801492DC                     (g_AreaCamera.angle.vz)
#define D_8018E9A1                     (g_SaveCardDirectory[0x11])
#define D_8018E9A4                     (*(s32_alias*)&g_SaveCardDirectory[0x14])
#define D_801C7F74                     (&g_WorldMapRegions[0].area_id)

/* On host, g_SaveData and g_Game are native C objects, never reached via PSX_ADDR(0x8014xxxx). */
#define PARTY_MENU_FLAGS()             (g_SaveData.party.menu_flags)
#define PARTY_FIELD_ORDER(i)           (g_SaveData.party.order[PARTY_ORDER_FIELD][i])
#define PARTY_BATTLE_ORDER(i)          (g_SaveData.party.order[PARTY_ORDER_BATTLE][i])
#define PARTY_FAIRY_EVENT_BASE()       (&g_SaveData.unk_C1B)
#define PARTY_FAIRY_EVENT_COUNTER(ptr) (*(ptr))
#define PARTY_LEADER_FACING_LIVE()     (g_Game.members[0].facing)

/* Native host runtime hooks. */
#ifndef DECOMP_ON_FRAME_BOUNDARY
#define DECOMP_ON_FRAME_BOUNDARY() ((void)0)
#endif
#ifndef DECOMP_EMI_LOAD_ENTRY
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) ((void)(load_arg), (void)(first_word), (void)(sz), 0)
#endif
#ifndef DECOMP_PLAY_LOGO_MOVIE
#define DECOMP_PLAY_LOGO_MOVIE() (0)
#endif
#ifndef DECOMP_SCRIPT_ROUTE_WAIT
#define DECOMP_SCRIPT_ROUTE_WAIT(ticks) (ticks)
#endif
#ifndef DECOMP_AREA_LOAD_REF
#define DECOMP_AREA_LOAD_REF(id, sym) ((void*)&(sym))
#endif
/* Handler-table cells hold the function's 32-bit PS1 code address on hosts too, so every table has its PS1 layout.
 * The native build defines DECOMP_GUEST_ADDR (the address of a named function) and DECOMP_GUEST_CALLBACK (the
 * loaded function at an address); a host build without that runtime only compiles the tables. */
#ifndef DECOMP_GUEST_ADDR
#define DECOMP_GUEST_ADDR(function) 0u
#endif
#ifndef DECOMP_GUEST_CALLBACK
#define DECOMP_GUEST_CALLBACK(addr) ((void (*)(void))0)
#endif
#define GUEST_CELL(function)          DECOMP_GUEST_ADDR(function)
#define CALL_GUEST(cell)              DECOMP_GUEST_CALLBACK(cell)
#define GUEST_CELL_AS(type, function) DECOMP_GUEST_ADDR(function)
#define CALL_GUEST_AS(type, cell)     ((type)DECOMP_GUEST_CALLBACK(cell))
#ifndef DECOMP_WORLD_MAP_REF
#define DECOMP_WORLD_MAP_REF(id, sym) (&(sym))
#endif
#ifndef DECOMP_COPY_KERNEL_ENTRY
#define DECOMP_COPY_KERNEL_ENTRY ((uptr)0)
#endif
/* Widescreen extent hook: extra horizontal columns per side beyond 320px (0 = retail 4:3).
 * All DECOMP_WS_* helpers below derive from this single hook. */
#ifndef DECOMP_WIDESCREEN_EXTRA_COLS
#define DECOMP_WIDESCREEN_EXTRA_COLS() (0)
#endif
#define DECOMP_WS_FULLSCREEN_X()     (-(s32)DECOMP_WIDESCREEN_EXTRA_COLS())
#define DECOMP_WS_FULLSCREEN_W()     (SCREEN_WIDTH + 2 * (s32)DECOMP_WIDESCREEN_EXTRA_COLS())
#define DECOMP_WS_FULLSCREEN_RIGHT() (SCREEN_WIDTH + (s32)DECOMP_WIDESCREEN_EXTRA_COLS())
#ifndef DECOMP_WS_RING_INSET
#define DECOMP_WS_RING_INSET(inset)                                                                          \
    ((DECOMP_WIDESCREEN_EXTRA_COLS() <= 0) ? (inset)                                                         \
                                           : (((inset) > ((DECOMP_WIDESCREEN_EXTRA_COLS() + 39) / 40))       \
                                                  ? ((inset) - ((DECOMP_WIDESCREEN_EXTRA_COLS() + 39) / 40)) \
                                                  : 0))
#endif
#define DECOMP_WS_CELL_CULL_X(sx)                                     \
    ((u32)((s32)(sx) + 0x32 + (s32)DECOMP_WIDESCREEN_EXTRA_COLS()) >= \
     (u32)(0x1A5U + 2U * (u32)DECOMP_WIDESCREEN_EXTRA_COLS()))
#define DECOMP_WS_SPRITE_CULL(actor, sx, sy)                                                                         \
    do {                                                                                                             \
        s32 ws_extra_ = (s32)DECOMP_WIDESCREEN_EXTRA_COLS();                                                         \
        if ((u16)((sx) + 0x40) > 0x1C0 || (u16)((sy) + 0x40) > 0x170) {                                              \
            (actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                           \
        } else {                                                                                                     \
            (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                          \
        }                                                                                                            \
        if ((u32)((s32)(s16)(sx) + 0x40 + ws_extra_) > (u32)(0x1C0 + 2 * ws_extra_) || (u16)((sy) + 0x40) > 0x170) { \
            return;                                                                                                  \
        }                                                                                                            \
    } while (0)
#define DECOMP_WS_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)                                              \
    do {                                                                                                            \
        s32 ws_extra_ = (s32)DECOMP_WIDESCREEN_EXTRA_COLS();                                                        \
        if ((((pad_r) + SCREEN_WIDTH) < (x)) || ((x) < -(s32)(pad_l)) || (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || \
            ((s16)(sy) < -(s32)(pad_t))) {                                                                          \
            SELF(Actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                      \
        } else {                                                                                                    \
            (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                         \
        }                                                                                                           \
        if ((((pad_r) + SCREEN_WIDTH + ws_extra_) < (x)) || ((x) < -(s32)(pad_l) - ws_extra_) ||                    \
            (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || ((s16)(sy) < -(s32)(pad_t))) {                               \
            return;                                                                                                 \
        }                                                                                                           \
    } while (0)
#define DECOMP_WS_EXPAND_TILE(tile)                                           \
    do {                                                                      \
        if ((tile)->x0 == 0 && (tile)->w >= SCREEN_WIDTH) {                   \
            (tile)->x0 = DECOMP_WS_FULLSCREEN_X();                            \
            (tile)->w  = (tile)->w + 2 * (s32)DECOMP_WIDESCREEN_EXTRA_COLS(); \
        }                                                                     \
    } while (0)
#define DECOMP_WS_CLOUD_START()       (DECOMP_WIDESCREEN_EXTRA_COLS() > 0 ? -1 : 0)
#define DECOMP_WS_LEFT_IF(cond, val)  ((cond) ? DECOMP_WS_FULLSCREEN_X() : (val))
#define DECOMP_WS_RIGHT_IF(cond, val) ((cond) ? DECOMP_WS_FULLSCREEN_RIGHT() : (val))

#endif /* TARGET_PSX */

#endif /* MATCH_MATCH_H */
