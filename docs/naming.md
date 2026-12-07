# Names

How a function, global, static, constant, macro, type, local, parameter or member is named, in the
game's words. A name needs evidence ([conventions: evidence](conventions.md#evidence)); a thing
with no fact keeps its address name (`func_<ADDR>`, `D_<ADDR>`, `unk_<OFF>`).

## Register

- system function → `TAG_PascalName` (`SND_SEPlay`, `EMI_Init`)
- game function → `Tag_PascalName` (`Battle_ApplyDamage`, `Item_Add`)
- global → `g_` + tag word + name (`g_BattleActors`, `g_SndVolume`)
- file static → `s_` + tag word + name (`s_BattleDamageScale`)
- type → PascalCase, no tag, no `_t` (`Battler`, `PartyMember`, `ScreenPoint`)
- constant, enum value, macro → `TAG_UPPER_SNAKE` (`BATTLE_ACTOR_MAX`, `SYS_DISPATCH_BYTE`)
- generic helper (`include/common/util.h`) → untagged capitals (`ABS`, `MIN`, `ARRAY_COUNT`, `BYTE_MASK`)
- local, parameter, member → `snake_case` (`item_id`, `party_slot`, `hp`)
- SDK, BIOS, hardware → unchanged (`CdControl`, `PADLup`, `GPU_GP0`)

Whole words, one spelling per concept across every image. A name is a game or engine name, as a game
programmer of the era would write it: `BattleEffect`, `EncounterTable`, `g_Party`, `timer`. It never
describes storage, offsets, widths or how the thing was found. A member keeps its `_XX` offset suffix
only while its role is unknown.

## Tags

The tag is the owner: the engine module or the game part that holds the code. System tags are
capitals, as SDL writes them; game tags are words. Every symbol carries one.

**Caller test.** A tag names a layer (`SYS_ GFX_ SND_ EMI_ CD_ INPUT_ Actor_ Script_ Menu_
UI_`) only when several parts call the code. Code one part calls takes that part's tag, wherever its
file sits. A compound tag (`FairyCasino_`) names a part inside a part. The tag is the module the function is linked in and its header, checked against the callers; a subject in the arguments (party, actor, area) never decides it.

Engine modules (`src/engine/<module>`):

| Module                          | Tag                       | Folders                            |
| ------------------------------- | ------------------------- | ---------------------------------- |
| boot, threads, frame, bits      | `SYS_`                    | `sys/boot`, `sys/flags`            |
| the game's own math             | `MATH_`                   | `sys/math`                         |
| pad                             | `INPUT_`                  | `input/pad`                        |
| disc drive                      | `CD_`                     | `cd/drive`                         |
| LZ77 decoder                    | `LZ77_`                   | `cd/lz77`                          |
| EMI archive loader              | `EMI_`                    | `emi/loader`                       |
| graphics, fades, palettes       | `GFX_`                    | `gfx/*`                            |
| sound, music, SE, XA            | `SND_`                    | `sound/*`                          |
| actor records and motion        | `Actor_`                  | `actor/task`, `actor/motion`       |
| actor script machine            | `Script_`                 | `actor/script`, `actor/ops`        |
| map, cells, heights, encounters | `Area_ AreaAction_`       | `area/*`                           |
| camera                          | `Camera_`                 | `camera`                           |
| world-map actors                | `WorldMap_`               | `worldmap`                         |
| party, characters, items        | `Party_ Char_ Item_`      | `party/*`                          |
| game loop and modes             | `Game_`                   | `state/mode`, `state/progress`     |
| scene host                      | `Scene_`                  | `state/scene`                      |
| field to battle hand-over       | `Game_`                   | `state/battle`                     |
| text, fonts, glyphs             | `UI_`                     | `ui/text`                          |
| windows, frames, boxes, lines   | `UI_`                     | `ui/window`                        |
| sprites, icons, cursors         | `UI_`                     | `ui/sprite`                        |
| message window and answers      | `UI_`                     | `ui/message`, `ui/message_answers` |
| panels and their tasks          | `UI_`                     | `ui/panel`, `ui/menu`              |
| list rows and scrollbars        | `UI_`                     | `ui/list`                          |
| memory card, save slots         | `SAVE_ Menu_ Char_ Item_` | `overlays/menu/shared`             |
| unnamed files                   | none                      | `slus`, `game/00`                  |

Game parts (`src/overlays`, `src/logo`):

| Part                    | Tag                                                                                                                              | Folder                                   |
| ----------------------- | -------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------- |
| area load, scene, setup | `Area_ UI_ Effect_ GFX_ Char_ Fairy_ FairyCasino_ FairyNickname_ FairyCopyShop_ FairyMusician_ FairyFortuneTeller_ FairySinger_` | `overlays/area`                          |
| battle                  | `Battle_ Actor_ Char_ Effect_ Menu_ UI_`                                                                                         | `overlays/battle`                        |
| battle magic            | `BMagic_ Effect_ Area_ Actor_`                                                                                                   | `overlays/bmagic`                        |
| boss                    | `Boss_ Effect_`                                                                                                                  | `overlays/boss`                          |
| player character        | `PlChar_`                                                                                                                        | `overlays/plchar`                        |
| scenario                | `Scene_ Party_ Actor_ Area_ GFX_`                                                                                                | `overlays/scenario`                      |
| menu screens            | `Menu_ UI_ Shop_ Master_ Shisu_ SAVE_ Item_ Party_ Char_`                                                                        | `overlays/menu`                          |
| title                   | `Title_`                                                                                                                         | `overlays/title`                         |
| logo                    | `Logo_`                                                                                                                          | `logo`                                   |
| fishing pond            | `Fishing_`                                                                                                                       | `overlays/area`                          |
| fairy village           | `Fairy_ FairyCasino_ FairyNickname_ FairyCopyShop_ FairyMusician_ FairyFortuneTeller_ FairySinger_ Menu_ Party_`                 | `overlays/commu`, `area175` to `area185` |
| well minigame           | `Well_`                                                                                                                          | `overlays/area`                          |

A constant or macro takes the tag in capitals (`BATTLE_`, `CAMERA_`). `MATH_TBL`, the EMI archive
magic, is a container tag.

`Field`, `World` and `Etc` are not tags: the disc has `BIN/WORLD##/AREA###` and no other map word. `World_`, `PAD_`, `Mem_`, `Matrix_`, `Data`, `Info` and
`Work` are not tags: use `WorldMap_`, `INPUT_`, `SYS_` and `MATH_`. A disc folder number is a tag only until the area's game term is proven.

A subject with its own family of functions is a tag; a new tag goes into the tables above in the same
change.

The first word after an engine tag is the subsystem (the folder under the module, or a family of three or more functions), and the function says its verb after it: `UI_TextDraw`, `UI_WindowDrawFrame`, `UI_SpriteDraw`, `UI_IconDraw`, `UI_CursorDraw`, `UI_MessageStartArea`, `UI_MessageAnswerSelect`, `UI_PanelOpenTask`, `UI_ListDrawItemRow`, `UI_ModeSet`; `GFX_PaletteLoad`, `GFX_FadeRunBlack`. `Actor_MovementUpdate`, `Script_AnimStepLoop`, `Script_OpsUpdateFlow`. `EMI_ArchiveLoad`, `EMI_PartyLoadArchives`, `EMI_VABLoadBody`. `Area_SceneInit`, `Area_EncounterPick`, `Area_HeightSample`. A word the subsystem repeats is dropped.

UI parts: shared text, fonts, glyphs and windows are `UI_`; the message window, its panels, answer
lists and area messages are `UI_Message*` and `UI_MessageAnswer*`; panels, cursors, sprites and icons are `UI_Panel*`, `UI_Cursor*`, `UI_Sprite*` and `UI_Icon*`; `Menu_` is only the menu screens' own code, and a widget
copied into another overlay keeps its name; battle panels and numbers are `Battle_`; a screen's own UI
and the numbers, gauges and rows it draws take the screen tag (`Shop_`, `Master_`, `Fairy_`, `SAVE_`,
`Menu_` for the start menu, `Title_` for the title).

## Vocabulary

One word per concept. A new name uses the `Word`; `Replaces` lists the words that name the same
concept. Two words stay only where the definitions differ. A word the SDK, the hardware or one of the
game's own records owns keeps its meaning (`Callback`, `Bank`, `Slot`, `Cell`); the game never renames it.

`Basis` says where the word comes from. **SDK** is the PlayStation SDK (PsyQ 3.7 headers, counted by
identifier); **period** is eleven open-source games of the same years (DOOM, Quake, Descent and the
like: PC code, so weaker evidence for a console game); **owner** is the owner's choice where the
evidence is silent or points the other way. Counts are unique identifiers; the research is
`EVIDENCE.md` of the vocabulary lane. A word that no row rejects is allowed where it fits: `Setup`,
`New`, `Make`, `Delete`, `Do`, `Process`, `Check`, `Test`, `context` and `system` are period words and
are not rejected; a name does not change to or from them for the word alone.

- Data table → the element plural; definition: An indexed sequence in memory, named for the plural of what its index selects; replaces: `Table`, `Array`, `Set`, `Pool`, `States`; `List` for a data table; basis: owner: no shared period word (list 417, table 278, array 447)
- Table of functions → `Handlers`; definition: The functions a state byte selects, named for the byte: `ModeHandlers` (byte 0x01), `StepHandlers` (0x02), `SubStepHandlers` (0x03); one entry is a `handler`; replaces: `Routines`, `Funcs`, `Procs`, `Steps`/`Modes` alone; basis: owner: period has `func` 389, `table` 318, `list` 439, `handler` 74, `routine` 15; SDK has no word
- Function-pointer element → `<Role>Callback`; definition: A function pointer typed for one signature, named for what the pointed-to function does; replaces: `Func`, `Proc`, `Fn`, `Cb`; basis: SDK: `Callback`/`CB` 26, `Proc` 7, `Func` 3
- Callback type → `Callback`; definition: The no-argument `void (*)(void)` entry; basis: SDK
- Event hook → `Hook`; definition: A function pointer the engine calls at one event; replaces: `Callback` for the pointer; basis: owner
- Scheduler thread → `Thread`; definition: One cooperative task the main loop runs each frame; replaces: `CallbackSlot`, `Callback` for the slot; basis: SDK: `OpenTh`, `TCB`; period `process` 98
- Dispatch → `Dispatch`; definition: Call one entry of a table by index; replaces: `Handle`; basis: owner: SDK silent; period `handle` 66 means handle an event
- Type → `Type`; definition: The category a retail value selects; replaces: `Kind`, `Class`; basis: period: `type` 620, `kind` 0 in the SDK and all eleven
- Index → `Index`; definition: A position in a runtime array; replaces: `Idx`; basis: period: `index` 375, `idx` 17
- Id → `Id`; definition: The value the retail data stores to identify a thing; basis: SDK `id` 69; period 460
- Slot → `Slot`; definition: A filled position in a fixed container the player sees; basis: period 67; tree 388
- Count and value → `Count`, `Value`; definition: How many elements a collection holds; a generic number whose role the type names; replaces: `Cnt`, `Amount`, `Quantity`; basis: owner: period `num` 954 and `max` 1,419 against `count` 417; `cnt` 46 (SDK `RCnt` only)
- Size → `Size`; definition: Bytes of storage a record, buffer or primitive takes; replaces: `Len` for bytes; basis: SDK: `size` 29; period 806
- Length → `Length`; definition: The number of elements or characters in a run; replaces: `Len`; basis: period: `length` 258, `len` 125
- Max and limit → `Max`, `Limit`; definition: The largest value of a quantity; a bound one operation stays within; basis: SDK `max` 17; period 1,419
- Buffer → `Buffer`; definition: A byte region that data passes through; replaces: `Buf`; basis: period: `buffer` 810, `buf` 158 (the SDK writes `buf` in 7 parameters)
- Current record → `work`; definition: The local that holds the running task's record: `work = SELF(Actor)`; its scratch cells are the member `vars[]`, so `work->vars[0]`; replaces: `self`, `scratch`, `record` for it; basis: SDK `work` 7 and the period's word for a work area; owner: `self = SELF(T)` reads as a tautology and makes `SELF` searches noisy. `Scratch` is only the hardware scratchpad (SDK `scratch` pointer)
- Temporary → `temp`; definition: A value held for a few lines when no game noun names it; replaces: `tmp`; basis: period: `temp` 173, `tmp` 24; SDK silent (weak)
- Queue → `Queue`; definition: A first-in first-out list of requests; basis: owner (not measured)
- Sound bank → `Bank`; definition: A VAB loaded into one SPU bank slot; basis: SDK
- Primitive packet → `prim`; definition: A GPU primitive packet or its pointer; replaces: `primitive`; basis: SDK: `prim` 15, `primitive` 0
- Current → `current`; definition: The item a loop or a state is on now; replaces: `cur`, `curr`; basis: period: `current` 281, `cur` 105
- Position and geometry → `Pos`, `Point`, `Coord`, `Vector`, `Offset`; definition: A position value; a point type; a fixed-point coordinate; a math vector; a displacement; replaces: `Position` for a point; basis: SDK `pos` 4, `coord` 8; period `pos` 284, `position` 164; `offset` 359 over `off` 164
- Destination and source → `dest`, `src`; definition: The target and the origin of a copy; replaces: `dst`; basis: SDK `dest` 2, `dst` 0; period `dest` 131, `dst` 47; `src` 110 and `source` 170 split
- Color, tint, RGB → `Color`, `Tint`, `RGB`; definition: A color value; a color delta; the packed pixel format; replaces: `Colour`; basis: SDK `color` 53; period 856, `colour` 17
- Flag and flags → `Flag`, `Flags`; definition: One bit; a word of packed bits; replaces: `Bits`, `flg`; basis: period: `flag` 480, `flg` 0; SDK `flag` 5
- Mask → `Mask`; definition: A bit pattern that selects bits; basis: period 250; SDK 5
- Selection → `sel`, `selection`, `Select`; definition: The chosen row or value; `cursor` is the highlight; basis: period: `sel` 48, `selection` 28, `select` 141; both stay, no rename between them
- Timer, counter, frame → `Timer`, `Counter`, `Frame`; definition: A countdown; a count of events; a count of rendered frames. The member is `timer`, never `tick`; replaces: `Countdown`, `Remaining` for a countdown; `Tick` as a noun for the value; basis: period: `timer` 171, `countdown` 19; SDK has none
- Wait and delay → `Wait`, `Delay`; definition: Hold until a condition; a count of frames before an action; basis: SDK `delay` 8, `wait` 2; period `wait` 289
- State phase → `Mode`, `Step`, `SubStep`; definition: The three state bytes of a task or machine: `mode` selects a mode table, `step` a step table inside it, `sub_step` a third; never `state` or `state_04`; replaces: `Kind` for either; basis: SDK `mode` 59; `Step` is the owner's: period `state` 347, `step` 77
- Initialize → `Init`; definition: Bring a system or record to ready for first use; replaces: `Create` as a lifecycle verb; basis: SDK: `init` 32; period 746. `Setup` and `New` are allowed where they fit (period 139, 186)
- Start and begin → `Start`, `Begin`; definition: Begin an ongoing operation; enter a discrete script or record; basis: SDK `start` 15; period `start` 252, `begin` 90
- End → `End`; definition: Finish a phase or record; replaces: `Finish`; basis: period: `end` 165, `finish` 26; SDK `end` 2
- Stop, exit, close → `Stop`, `Exit`, `Close`; definition: Stop a playback; leave a system; close a window; basis: SDK: `stop` 9, `close` 6, `exit` 3
- Quit → `Quit`; definition: The player's command to abandon an activity (disc word: name entry, shop, fishing); replaces: `Exit`, `Leave` for it; basis: owner: an SDK shutdown keeps the SDK's `Quit` (`SpuQuit`)
- Free, release, remove → `Free`, `Release`, `Remove`; definition: Release a slot; give up a claim; take an element out of a collection; replaces: `Destroy`, `Kill`; basis: SDK `free` 4, `remove` 2; period `free` 146, `remove` 81; `Delete` (117) is allowed
- Reset and clear → `Reset`, `Clear`; definition: Restart a system; zero one record's fields; basis: SDK: `clear` 13, `reset` 7; period 222, 146
- Open → `Open`; definition: Open a player-visible window, panel or shop; basis: SDK `open` 13
- Update, tick, run → `Update`, `Tick`, `Run`; definition: Run a frame, including the function that dispatches on `mode` or `step`; advance a countdown; execute one named action; replaces: `Exec`, `Handle` for a frame; basis: period: `update` 195, `run` 65; SDK silent. `Do` (515) and `Process` (98) are allowed
- Read and load → `Read`, `Load`; definition: Transfer bytes from the device; bring a resource into memory; replaces: `Fetch`; basis: period: `read` 413, `load` 371
- Get and find → `Get`, `Find`; definition: Read one known value; search and return `GAME_NONE`; replaces: `Lookup`, `Search` as a verb; basis: SDK `get` 100; period 1,375
- Set, write and save → `Set`, `Write`, `Save`; definition: Write one value by key; write a record back; write the memory card; replaces: `Store`, `Put`; basis: SDK: `set` 220 (`Put` only in `PutDispEnv`/`PutDrawEnv`)
- Verdict about a state → `Check`; definition: Report whether a state holds; replaces: `Probe`; basis: period: `check` 436, `test` 77; SDK `check` 2, `test` 2; `Probe` is 0 in the SDK and all eleven. The tree's `Test` names stay
- Yes/no questions → `Is`, `Has`, `Can`; definition: A property, a possession, an ability; basis: SDK `IsEndPrim`; period `is` 142
- Create, alloc, spawn, add → `Alloc`, `Spawn`, `Add`; definition: Claim a slot; place it in the world; append an element; replaces: `Append`, `Insert`; basis: SDK `alloc` 5, `add` 5; period `add` 325, `spawn` 188. `Create`, `New`, `Make` are allowed
- Do nothing → `DoNothing`; definition: A function with an empty body; basis: owner: SDK writes `dmy_` (37); period `idle` 27, `empty` 10
- Draw, show, display → `Draw`, `Show`, `Display`; definition: Queue primitives; make a message visible; the hardware display buffer; replaces: `Render`; basis: SDK `draw` 23; period `draw` 1,103, `render` 109
- Pad → `Pad`; definition: The controller; replaces: `Key`, `Joy`; basis: SDK `pad` 26
- Character and char → `Character`, `Char`; definition: The record and its id; the function and constant tag; replaces: `Chara`; basis: owner (not measured)
- Party, party member, player → `Party`, `PartyMember`, `Player`; definition: The group; one member record; a playback object; replaces: `Member` for a party member; basis: owner
- Enemy and boss → `Enemy`, `Boss`; definition: The BENEMY definition and its battle row; a boss battle module; replaces: `Monster`; basis: owner
- Message, text and string → `Message`, `Text`, `String`; definition: A message request or window; game text content; a byte sequence; replaces: `Msg`; basis: period: `message` 363, `msg` 214 (no shared habit)
- Anim, animation, motion → `Anim`, `Animation`, `Motion`; definition: The actor's animation stream; a frame sequence; physical movement; basis: owner
- Effect, magic, ability, skill → `Effect`, `Magic`, `Ability`, `Skill`; definition: A visual effect; the battle magic program; the ability record; an ability of type SKILL; replaces: `Fx`, `Spell`; basis: owner
- Item → `Item`; definition: The item records and their ids; replaces: `Goods`; basis: owner
- Area, map, scene, field → `Area`, `Map`, `Scene`, `Field`; definition: The level; its grid data; what the scene window runs; the field state; basis: owner
- World map → `WorldMap`; definition: Code and data only the world-map areas use; replaces: `World` in a code name; basis: owner
- Later-era words → none; definition: `manager`, `controller`, `variant` as a type or an index, `helper`: say what the thing does; replaces: `Manager`, `Controller`, `Variant`, `Helper`; basis: period: `manager` 32 in 2 of 11, `controller` 14, `variant` 18 in 1, `helper` 0; SDK 0. `FairyVariant`, a visual variation, stays

Conventions the owner settled and the period code does not follow; they stay and no lane renames
them without the owner:

- `g_` prefix on a global → 1,412 names (89% of globals); period code: none (63%) or a module prefix (16%); the SDK has none
- `count` over `num` → `count` 480, `num` 3; period code: `num` 954, `count` 417; `cnt` 46
- `step` as the state-machine word → `step` 1,022 identifiers, `state` 224; period code: `state` 347, `step` 77
- `DoNothing` → 7 functions and a phrase; period code: SDK `dmy_` 37; period `idle` 27, `empty` 10, `null` 8

## Functions

A function name takes one of two orders:

1. **Verb first**, the default: `Tag_VerbObject`. The tag, an underscore, a verb, then the thing
   acted on: `Party_MemberAdd`, `Battle_FindTarget`, `Shop_Buy`.
2. **Object first**, for a family: `Tag_ObjectVerb`. When three or more functions under one tag act
   on the same object, the object comes first, so the family sorts together, as PsyQ writes
   `SsSeqOpen`, `SsSeqPlay` and `SsSeqClose`: `UI_MessageWindowOpen`, `UI_MessageWindowClose`,
   `UI_MessageWindowDraw`.

Count the family across the whole tree. Two functions are not a family. When a third member gets a
name, rename the other two in the same change. A qualifier goes last when two functions differ
(`Battle_TargetNext`, `Battle_TargetPrev`). The subject is the tag, never a word glued to the verb
(`UI_MessageAnswerSelect`). One verb per concept: the [vocabulary](#vocabulary) fixes each verb's meaning. `NextStep` advances a step counter and `SetState` sets a state; `Play`, `Stop`, `Wait` and `Apply` mean what they say.

A function the game calls through a table or a hook takes a plain name for what it does, never a
`Cb`, `Callback`, `Handler` or `Routine` suffix: in PsyQ, `Callback` names the function that registers one. One
function pointer the engine calls at an event is `g_<Tag><Event>Hook`.

The name test, for every name: it says what the thing is for in the game, what the player or the
engine sees; it has at most three words after the tag (`Effect_FollowTarget`, not
`Effect_CopyBattlerCoordsSetTimers`); its word order follows the two orders above; it has no `And`
and no step list; it has no storage words (no field names, offsets, flag numbers or widths); a
colleague could guess it before reading the body (`Item_Add`, `Battle_EndTurn`, `Shop_Buy`).

## Variables, parameters and members

Locals, parameters and members are `snake_case`, with no Hungarian prefixes (`p`, `n`, `i`). The
word says what kind of number it is:

- `<thing>_id` → which thing in the game's data; the retail fixed-width integer (`item_id`, `character_id`)
- `<thing>_index` → a position in a runtime array (`fairy_index`, `battler_index`)
- `<thing>_slot` → a position in a fixed container the player sees (`party_slot`, `save_slot`)
- `<thing>_count` → how many (`item_count`)
- `<thing>_type` → a category (`ability_type`)
- `mode` → a system's current state (`mode`)
- `step`, `sub_step` → the second and third state byte of a task or machine (`step`, `sub_step`)
- `timer` → a countdown byte or word (`timer`)
- `vars`, `args` → a record's scratch cells (0x03); the values a spawner passes (`vars[4]`, `args[2]`)
- `cursor` → a byte pointer that walks a buffer (`cursor`)

A per-frame amount is a `_delta` or `speed` (`vz_delta`), never `_step`. No `kind` and no `class`. A loop counter with no other meaning is `i` or `j`. Parameters put the
thing acted on first.

A member name states the role, never the width or the offset. An unknown member is `unk_3C` with a
`/* 0x3C */` comment; padding is `pad_3C`. Two members that would share a name take a more specific
role (`tint_mode` and `blend_mode`, not `mode_a`). One name per member in every image; a divergence
is open work until the use sites decide the role word.

## Globals, arrays, structs and unions

Name each one for what the game keeps in it, in the words its programmer would use:

- one value → `g_<Tag><Thing>`, singular (`g_ShopSelectedItem`, `g_PartyCount`)
- a system's state → `g_<Tag>State`, one per system, typed `<Tag>State` (`g_ShopState`)
- an array → the plural of one element, sized by its `_COUNT` (`g_Weapons[WEAPON_COUNT]`, `g_PartyMembers`)
- parallel arrays → the shared noun, then what each holds (`g_InventoryIds`, `g_InventoryCounts`)
- a struct → the game noun, singular (`Battler`, `ShopStock`, `EncounterTable`)
- a struct inside one → the member named for its role (`stats`, `coord`, `cursor`)
- a union → the value, with one member per role it plays (`argument`: `item_id` or `ability_id`)
- a pointer to a record → the record's own noun (`Battler* battler = &g_Battlers[i];`)
- a yes/no local → the state word (`found`, `done`, `visible`)
- a counter → `timer` counts down to zero; `frame` counts up from zero (`timer`, `frame`)

Locals use short game words: `battler`, `item`, `price`, `page`, `cursor`, `count`. A temporary that
matching forces keeps the name of the value it holds.

### Nested members

A large record groups a run of members that has one meaning. Each group needs evidence: the code
reads the members together, copies them as a unit, or a shared type already names them.

## Types

Types are PascalCase with no tag. A game concept that shares a layout gets its own typedef of the
shared type, with its comment, so the meaning stays when the layout is reused. A two-letter acronym in a type name is
written in capitals (`UIMode`), matching its function tag.

Generic value types are `Vec<n><U|S><bits>` (`Vec2S8`, `Vec2U16`, `Vec3S16`, `Vec3S32`; `RGBU8` for colours):
`n` members `x`, `y`, `z` of that sign and width, packed. Where the SDK has the exact layout, its type
stands (`DVECTOR`, `SVECTOR`, `VECTOR`, `CVECTOR`, `RECT`). A 16.16 member is a `Coord`. A role type
(`Pos2`, `Cell2`, `Offset2`, `Step2`, `WorldPos`, `SpriteScale`, `Angle3`) is a `typedef` of one of these. A loose
scalar or a private struct of the same shape takes the generic type where the bytes stay the same.

A role that recurs gets one typedef over the shared block (`DVECTOR`, `Vec3S32`, `Coord3D`, `SVECTOR`,
...), in the header that owns its domain, and every member, parameter and global of that role uses it
(`WorldPos`, `SpriteScale`, `CameraAngle`). A one-off keeps the block type and carries the role in its
member name. Never one typedef per member, never a second layout.

Every module payload starts with `OverlayHeader` (`sys/emi.h`). A prologue that carries more
data is `<Owner>OverlayHeader` and nests it as its first member (`FairyVillageOverlayHeader`); the
word is `Header`, never `Head`.

### Storage words

A name says what a thing is, never how it is stored or found. Drop the storage word; what is left is
usually the name. The same holds for `Ref`, `View`, `Window`, `Row`, `Scratch`, `_ADDRESS` and
`_OFFSET` in a new name.

- width → `Byte`, `Half`, `Word`, `Bytes`, `Words`; write instead: the role; `unk_<OFF>` until it is known
- shape → `Record`, `Rec`, `Entry`, `Row`, `Block`, `Chunk`, `Raw`; write instead: the thing itself: `BattlePanel`, not `BattlePanelRow`
- a second view → `View`, `As<Type>`; write instead: a union member named by role; a byte or half of one value is `LOBU(x)`, `LOH(x)` (`include/common/util.h`)
- nothing → `Data`, `Info`, `Obj`, `Object`, `Work`, `Misc`; write instead: what it holds: `FishingState`, not `Area030Work`
- a number → `Table6`, `Area016`, `Callback3`; write instead: what the index selects (`g_BattleCommands`); the place or system once proven (`Fishing`, `Town`)
- a category → `Kind`, `Class`; write instead: `Type`: `BattleOwnerType`, not `BattleOwnerKind`
- a saved key → `Ptr`, `Buf`, `Tmp`, `Cur`, `Idx`, `Cnt`, `Obj`, `Ctrl`, `Mgr`, `Spr`; write instead: the word: `index`, `count`, `buffer`, `current`, `temp`, the thing a pointer names
- a callable → `Handler`, `Proc`, `Routine`, `Cb`; write instead: the action the function runs; `<Role>Callback` for a pointer type, `Callback` for `void (*)(void)`

One exception: a record that exists only to make a struct assignment give the retail block move
is a copy unit from `include/common/copy.h` (`Cpy16`, `Cpy16u`), named for its size and
alignment (`u` unaligned) because it has no role.

A storage word stays when it is the game's or the hardware's own term: a save `Slot`, a menu `Row`
the player sees, the PlayStation `Scratchpad`, an SDK name.

## Tables

- A table is the plural of what its index selects, in game terms: `g_Weapons`, `g_AreaEncounters`,
  `g_BattleTurnPhases`, `g_SceneEvents`.
- A sequence is named for what happens.
- A table of the functions a state byte selects is named for that byte: `g_<Owner>ModeHandlers`,
  `g_<Owner>StepHandlers`, `g_<Owner>SubStepHandlers`. `SYS_DISPATCH_TASK` takes the member (`step`), not an offset. A step table that must stay a record to match is the record
  `<Owner>StepHandlers` with the member `steps`. A table of data keeps the plural of what it
  holds (`g_FacingOffsets`); `Steps` and `Modes` alone name no table.
- No wrapper type and none of the [rejected words](#vocabulary) for a data table. A player-visible menu
  list keeps `List`; a map's grid data keeps `Map` (`MapCell`, `AreaMapBundle`).
- The element type carries the mechanism: `<Thing>Func`, one type per signature. The no-argument
  entry `void (*)(void)` is `Callback` (`include/common/callback.h`).
- Until the index is known, a table keeps its address name. Per-image tables of different tasks
  never share a numbered name.

## Constants and macros

A value gets a name only when a header, the SDK, a string or a table gives it one meaning; one
number may carry two names when two consumers use it differently. A power of two alone does not
prove a flag. Which form a value takes: [values](conventions.md#values).

The generic helpers in `include/common/util.h` stay untagged capitals
([helpers](conventions.md#game-helpers)).

## Game terms

- Character id → `character_id` (`CHAR_ID_*`, 11 values with forms)
- Character data → `Character`, `g_Characters[CHAR_INDEX_COUNT]`, `g_CharSlot[id]`
- Battle participants → `Battler`; `PartyMember`, `EnemyBattler`
- Enemy definition → `Enemy` (the BENEMY definition)
- Item category 3 → `Accessory` (`g_Accessories`, `AccessoryId`, `ACCESSORY_*`, `ITEM_CATEGORY_ACCESSORY`): the worn accessories, the fishing lures and the rods, one table

A game object keeps the short noun the disc, the retail text or the reference notes use, without a
system prefix, when the noun means one thing across the game. A system prefix is added only where
two systems have their own thing under one noun. `B` in a disc label marks the battle copy
(`BPLCHAR`, `BENEMY`, `BMAGIC`).

### Disc words

- `BATTLE` → battle program
- `BENEMY` → `Enemy`
- `BMAGIC`, `MAGIC#` → magic (`BMagic_` in battle)
- `PLCHAR`, `BPLCHAR` → character archive
- `PLP###` → code of one party: the three digits name its characters (`PLP012`: Ryu, Nina, Garr)
- `COMMU00` to `COMMU05` → Fairy Village: the village program (`COMMU00`) and its event scripts (`COMMU01` to `COMMU05`)
- `BATE` → ability menu (`Game_AbilityMenuLoad` loads it)
- `SHISU` → the scena11 shisu screen, where the player mixes the four ingredients (`Game_ShisuLoad` loads it)
- `SISYOU` (師匠) → `Master` menu
- `SHOP` → shop program
- `START` → start menu
- `GAME` (slot 0 / slot 1) → engine `game`; `title` screen
- `BGM###`, `COMN_SE` → music (`BGM`), sound effect (`SE`)
- `SCENA##`, `SCE##EF*` → scene controller, scene effect
- `WORLD##/AREA###` → area code
- `SLUS_004.22` → main executable
- `LOGO/LOGO.EXE` → logo player

Archive families (`BGM`, `BENEMY`, `BOSS`, `BMAGIC`, `BPLCHAR`, `PLCHAR`, `ETC`, `SCENARIO`) name
shipped containers, not code folders. Where each disc label lives in the tree: [tree](layout.md#tree).

## One name

The same name appears in C, Rust, JSON fields, asset types, docs and the status site. An old name is
deleted, not aliased. A `#define NAME func_<ADDR>` alias is debt to fold into the row, not a name.
Every symbol has one declaration ([lowest scope wins](layout.md#lowest-scope-wins)); a second name for one
address is a cast macro, not a second `extern`. A rename never deletes a fact: the comment moves
with the name.

A copy of a function in another image keeps its name. When the same link sees both copies (an overlay
copy of an exe function), the copy takes `<Name>_<ADDR>` at its own address, and its row is an alias
row whose `source` names the copy it duplicates. Never `_<image>`.

## Grep

`git grep -w NAME` finds every use and its evidence, so each fact has one spelling and sits on one
line.

- Write a name in full. Build no name by token pasting (`##`) and split none across lines when the
  match allows it.
- A table row is one line: a `config/symbols/<image>.toml` row, a data-table entry, a `@source` line.
- A rename changes every spelling in one commit ([renames](#renames)); no second name stays.
- A base plus offset (`&D_80144952 + 0x16`) hides the symbol at the sum. Name that symbol when the
  bytes still match; keep the sum only where the name changes them.
- A macro that wraps an address name (`ENEMY_COMBATANT`, `BATTLE_ACTIVE_WORK`) hides the name from
  its users. Search the macro name too.

## Spelling

US English in prose and in names, as the US game text spells it: `color`, `behavior`, `center`,
`defense`. The project's own words, used in place of the game text's: `Fairy` (`Fairy`, `FAIRY_*`)
for "Faerie". Retail text keeps its spelling (`ITEM_FAERIE_TIARA`, "Faerie Tiara"). SDK names keep
theirs (`CdlPause`, `SpuSetKey`).

An acronym is written in capitals in every name the game's own code defines, global, function and type alike:
`UI`, `SE`, `CD`, `HP`, `AP`, `AI`, `SPU`, `HUD`, `XA`, `BGM`, `VRAM`, `OT`, `RGB` and `VAB` (`g_UIPanelTasks`, `UIMode`, `g_CDState`,
`Battle_HealFullHP`, `Area_DrawHUD`, `g_SndSEVolumeL`, `SND_QuitSPU`). `Id` is a word, not an acronym.
SDK names keep theirs (`CdControl`, `SpuInit`, `SeAutoPan`), and so do the SDK's own library symbols.
`SE` is the disc's word for a sound effect, as `BGM` is for music (`BIN/BATTLE/BATL_SE`, `COMN_SE`):
`SND_SEPlay(u16 se_id)`.

## Renames

A rename is one change: the evidence row, every user in C, Rust, JSON, the docs and the wiki, and
the unit file named for the function, proven byte-exact in every touched image. Search for the
address and the old name as well as the new one ([steps](#rename-steps)).

A named function or global keeps its address name in a one-line comment directly above its
definition and its header declaration, so a search for the address name from assembly, a diff or
old notes still finds it. The rename that names the address writes the line.

```c
/* Area_DeisDissolveUpdate */
MATCH void UI_MessageAnswerOpen(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(2, 4);
}

/* D_80148627 */
extern volatile u8 g_BattlePanelStep;
```

### Rename steps

`tools/symbol.py rename` adds the symbol's `config/symbols/<image>.toml` row with its `source`, rewrites every
tracked user (definition, prototypes, uses, `config/`), keeps the address name in a comment and moves
the unit file. Then prove every touched image with `check-<image>`:

```sh
tools/symbol.py rename func_<ADDR> <Name> --image <target> --local --source "<description>" --dry-run
tools/symbol.py rename func_<ADDR> <Name> --image <target> --local --source "<description>"
tools/symbol.py params <Name> old=new ...     # parameter names: definition and prototypes
```

A named symbol is one name in every image, so `rename` changes its row in every table that has it. An
address name is unique only per image: give `--image <target>` once per image that holds the twin at
that address; a twin at another address is another call. `--local` or `--scope PATH...` limits the
files; the resident images (`exe/slus_004_22`, `emi/etc/game/00`) rename with no scope.
`tools/symbol.py add` writes a row without a rename, and `tools/symbol.py refs` ranks the units to
name first.
