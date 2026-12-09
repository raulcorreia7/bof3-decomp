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

/* Record packing: the retail compiler packs odd-offset rows; non-GNU compilers get plain C. */
#ifdef __GNUC__
#define PACKED     __attribute__((packed))
#define ALIGNED(n) __attribute__((aligned(n)))
#else
#define PACKED
#define ALIGNED(n)
#endif

/* Call fn as retail did, without its prototype: arguments get only the default promotions. */
#define FAKE_NO_PROTO(fn)        ((void (*)())(fn))

/* Retail frame bytes that no statement, struct, array, spilled argument or
 * local type explains: n unused objects of type, declared the same in every mode
 * (the size only matters when matching). */
#define FAKE_STACK_PADS(type, n) type stack_pad[n]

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

/* Native host runtime hooks: compiled out in matching PS1 builds. */
#define DECOMP_ON_FRAME_BOUNDARY()                      ((void)0)
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
#define DECOMP_PLAY_LOGO_MOVIE()                        (0)

#else /* !TARGET_PSX (native host build) */

#define FAKE_BARRIER()
#define FAKE_REG(type, name, reg)     type name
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

#define D_801490BA_byte         (*(s8*)&D_801490BA)
#define D_801490BB_byte         (*(u8*)&D_801490BB)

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
#define g_PartyStage                                  (g_ScratchPad.cells.bytes)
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
#define g_ScriptVarsWord                              (*(u32*)g_ScriptVars)
#define g_AreaCameraOffsetZHalf                       (*(u16*)&g_AreaCameraOffsetZ)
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

/* g_SysThreads */
#define g_GameEntryStateWord                          (*(u32*)&g_SysThreads[0].tail.game_entry.state)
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
#define g_BattleListCursor                            (g_UIPanelTasks[17].flags)
#define g_BattleMessageState                          (g_UIPanelTasks[4].state)
#define g_BattlePanelMode                             (g_UIPanelTasks[18].state)
#define g_BattleTargetCursorCol                       (g_UIPanelTasks[18].u.addr.unk_10)
#define g_StartPanels                                 (&g_UIPanelTasks[11])
#define g_StartSkillLatch                             ((u8*)&g_UIPanelTasks[19])
#define g_StartSkillWindow                            ((u8*)&g_UIPanelTasks[16].v)

/* Scratchpad g_Self alias in battle_15 */
#define g_BattleWorkCell                              (*(uptr*)&g_Self)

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

#endif /* TARGET_PSX */

#endif /* MATCH_MATCH_H */
