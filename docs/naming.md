# Names

How symbols, types, locals, and members are named in the game's words. Every name needs retail
evidence ([conventions: evidence](conventions.md#evidence)); without evidence, keep the address name
(`func_<ADDR>`, `D_<ADDR>`, `unk_<OFF>`). Folder tag enforcement lives in `config/naming_tags.toml`;
rejected words, acronyms, address names, and alias macros are enforced by `tools/checks/names.py`.

## Register

- System function: `TAG_PascalName` (`SND_SEPlay`, `EMI_Init`)
- Game function: `Tag_PascalName` (`Battle_ApplyDamage`, `Item_Add`)
- Global / file static: `g_<Tag><Name>` / `s_<Tag><Name>` (`g_BattleActors`, `s_BattleDamageScale`)
- Type: `PascalCase`, no tag, no `_t` (`Battler`, `PartyMember`, `ScreenPoint`)
- Constant, enum, macro: `TAG_UPPER_SNAKE` (`BATTLE_ACTOR_MAX`, `SYS_DISPATCH_BYTE`); generic
  helpers in `include/common/util.h` are untagged capitals (`ABS`, `MIN`, `ARRAY_COUNT`)
- Local, parameter, member: `snake_case` (`item_id`, `party_slot`, `hp`)
- SDK, BIOS, hardware: unchanged (`CdControl`, `PADLup`, `GPU_GP0`)

## Tags and the caller test

The tag names the owning module or game part (enforced per folder by `config/naming_tags.toml`).

**Caller test:** Use a shared layer tag (`SYS_`, `GFX_`, `SND_`, `EMI_`, `CD_`, `INPUT_`, `Actor_`,
`Script_`, `Menu_`, `UI_`) only when multiple parts call the code. Code called by a single part takes
that part's tag, regardless of which file it sits in. The module linked in and its callers decide
the tag, never an argument's type.

- After an engine tag, put the subsystem first when a module has sub-families (`UI_TextDraw`,
  `UI_WindowDrawFrame`, `GFX_PaletteLoad`, `Actor_MovementUpdate`, `Script_OpsUpdateFlow`).
- UI split: shared widgets are `UI_` (`UI_Message*`, `UI_Panel*`, `UI_Cursor*`, `UI_Sprite*`,
  `UI_Icon*`); `Menu_` is only the menu screens' own code; battle UI is `Battle_`; a screen's own UI
  takes the screen tag (`Shop_`, `Master_`, `Fairy_`, `SAVE_`, `Title_`).
- Cross-image copies: an identical copy in another overlay keeps its name. When the same link sees
  both copies (an overlay copy of an exe function), name the overlay copy `<Name>_<ADDR>` with an
  alias row citing the original, never `_<image>`.

## Functions: verb-first vs object-first

1. **Verb first (default):** `Tag_VerbObject` (`Battle_FindTarget`, `Shop_Buy`).
2. **Object first (family of 3+):** `Tag_ObjectVerb` when three or more functions across the tree
   under one tag act on the same object, matching PsyQ (`SsSeqOpen`/`SsSeqPlay`/`SsSeqClose` →
   `UI_MessageWindowOpen`, `UI_MessageWindowClose`, `UI_MessageWindowDraw`). When a third member is
   named, rename the first two in the same change.

Qualifiers go last (`Battle_TargetNext`, `Battle_TargetPrev`). A function called through a table or
hook takes a plain action name, never a `Cb`/`Callback`/`Handler`/`Routine` suffix (in PsyQ,
`Callback` names the registration function). One function pointer called at an event is
`g_<Tag><Event>Hook`.

Name test: max three words after the tag, no `And` or step list, no storage words (`Byte`, `Word`,
`Record`, `Entry`, `Block`, `Raw`, `Data`, `Info`, `Work`, `View`).

## Semantic distinctions

- `_id` vs `_index` vs `_slot`: `<thing>_id` is the retail data identifier (`item_id`,
  `character_id`); `<thing>_index` is a position in a runtime array (`battler_index`); `<thing>_slot`
  is a fixed player-visible container position (`party_slot`, `save_slot`).
- `mode`, `step`, `sub_step`: the three state-machine bytes of a task (`0x01`, `0x02`, `0x03`).
- `timer` vs `frame` vs `counter`: `timer` counts down to zero; `frame` counts up rendered frames;
  `counter` counts events. Per-frame increments are `_delta` or `speed`, never `_step`.
- `work`: the local holding `SELF(Type)` (`work->vars[0]`). `Scratch` is only the PS1 hardware
  scratchpad. `vars` are a record's scratch cells (`0x03`); `args` are values passed by a spawner.
- `cursor`: a byte pointer walking a buffer, or a UI highlight (`sel`/`selection` is the chosen
  value).
- Tables: data tables are the **plural** of their element (`g_Weapons`, `g_FacingOffsets`). Function
  dispatch tables are `g_<Owner>ModeHandlers` / `StepHandlers` / `SubStepHandlers` (elements typed as
  `Callback` for `void (*)(void)` or `<Role>Callback`). Cooperative main-loop tasks are `Thread`.
- Verbs: `Init` (first-use setup), `Reset` (restart system) vs `Clear` (zero fields); `Get` (known
  value) vs `Find` (search returning `GAME_NONE`); `Update` (run a frame/dispatch) vs `Tick`
  (advance countdown) vs `Run` (execute one action); `Quit` (player abandons activity) vs `Exit`
  (leave system) vs `Close` (close window).

## Types

- Generic value types: `Vec<n><U|S><bits>` (`Vec2S8`, `Vec3S16`, `RGBU8`), or PsyQ types when layouts
  match (`DVECTOR`, `SVECTOR`, `VECTOR`, `CVECTOR`, `RECT`). A 16.16 fixed-point value is `Coord`.
- Role typedefs: a recurring role gets one `typedef` over the shared block (`WorldPos`, `SpriteScale`,
  `CameraAngle`) in its owning header; one-offs keep the block type and name the role in the member.
- Module prologues: every payload starts with `OverlayHeader` (`sys/emi.h`); extended prologues are
  `<Owner>OverlayHeader` nesting `OverlayHeader` as the first member (never `Head`).
- Unknown/padding members: `unk_<OFF>` / `pad_<OFF>` with a `/* 0xXX */` offset comment.

## Game terms

- Character id: `character_id` (`CHAR_ID_*`, 11 values including forms)
- Character data: `Character`, `g_Characters[CHAR_INDEX_COUNT]`, `g_CharSlot[id]`
- Battle participants: `Battler`, `PartyMember`, `EnemyBattler`
- Enemy definition: `Enemy` (from `BENEMY`)
- Item category 3: `Accessory` (`g_Accessories`, `AccessoryId`, `ACCESSORY_*`,
  `ITEM_CATEGORY_ACCESSORY`), covering worn accessories, fishing lures, and rods in one table
- Leading `B` in a disc label marks the battle copy (`BPLCHAR`, `BENEMY`, `BMAGIC`).

### Disc words

| Disc label             | Meaning                                                                 |
| ---------------------- | ----------------------------------------------------------------------- |
| `SLUS_004.22`          | Main executable (`src/engine/slus`)                                     |
| `LOGO/LOGO.EXE`        | Logo player (`src/logo`, separate address space)                        |
| `GAME` (slot 0 / 1)    | Engine `game/00`; `title` screen                                        |
| `BATTLE`               | Battle program                                                          |
| `BENEMY`               | `Enemy` definitions                                                     |
| `BMAGIC`, `MAGIC#`     | Battle magic (`BMagic_`)                                                |
| `PLCHAR`, `BPLCHAR`    | Player character archives (field / battle)                              |
| `PLP###`               | Party code; digits name its characters (`PLP012`: Ryu, Nina, Garr)      |
| `COMMU00` to `COMMU05` | Fairy Village (`COMMU00` program, `COMMU01` to `COMMU05` event scripts) |
| `BATE`                 | Ability menu (`Game_AbilityMenuLoad`)                                   |
| `SHISU`                | `scena11` shisu mixing screen (`Game_ShisuLoad`)                        |
| `SISYOU` (師匠)        | `Master` menu                                                           |
| `SHOP` / `START`       | Shop program / start menu                                               |
| `BGM###`, `COMN_SE`    | Music (`BGM`), sound effects (`SE`)                                     |
| `SCENA##`, `SCE##EF*`  | Scene controller, scene effect                                          |
| `WORLD##/AREA###`      | Area code                                                               |
