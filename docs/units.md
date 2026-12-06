# Units

How the source splits into translation units, how the build turns them into the disc, and the plan
that moves every image from one file per function to one file per original object.

## The model

One `.c` file is one object of the retail link: the functions it compiled, in link order, with the
data only those functions use. The retail bytes show where an object ends ([evidence](#evidence));
where they show nothing, the image or engine module is one unit, the smallest grouping that needs no
invented history.

| Item                               | Rule                                                                                                                                                                                                                                                                                                                                                        |
| ---------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| unit file                          | the bodies in address order, after the image or module header include and the unit's own data; one `c` row of the image's `splat.yaml` at its first function                                                                                                                                                                                                |
| unit name                          | an image with one unit: the place, spell or boss it is when the wiki identifies it, else `<archive>_<slot>.c` ([file names](#file-names)); several units: `<role>.c` in lower snake case for what the unit does (`battle_hooks.c`); a role read from the bodies when the functions are unnamed; no unit file or `c` row is named by an address or an offset |
| header                             | one per image (`<archive>_<slot>.h`) and one per engine module (`<module>.h`), as [layout](layout.md#lowest-scope-wins) says; a unit has no header of its own                                                                                                                                                                                               |
| shared source                      | a body or run of bodies that several images link: one `.inc.c` under `src/overlays/<group>/shared/` or `src/shared/`, included where it sits in each unit; the unit is the only includer in its image, so no thin wrapper file exists                                                                                                                       |
| same source, other table           | each image keeps its unit and includes the shared body; the value that differs is a setting in the image header ([shared bodies](conventions.md#shared-bodies))                                                                                                                                                                                             |
| `.rodata`                          | compiler-made: jump tables and literals stay inside the unit; the zero fill before the next unit's tables is a row of its own (a one-word data file today)                                                                                                                                                                                                  |
| `.data`, `.bss`                    | a table only one unit uses is defined in that unit, `static` once no other unit reads it; a table several units read stays in the image's data file with one `extern` in the image header                                                                                                                                                                   |
| draft (`NON_MATCHING`)             | stays inside its unit with its `#else INCLUDE_ASM`; the split writes one assembly file per function of a `c` row, each with the unit's header                                                                                                                                                                                                               |
| hand assembly (`asm/<image>/hand`) | its own row and object, as in the original link                                                                                                                                                                                                                                                                                                             |
| PsyQ member                        | the SDK object itself (`config/sdk/library-units.jsonl`); it bounds the game objects around it                                                                                                                                                                                                                                                              |

## Evidence

Measured over all 428 images (12,529 functions). The scripts and per-boundary rows are outside the
repository (`~/.cache/bof3-swarm/tu/`); this table is the rule they found.

| Signal                  | What the bytes show                                                                                                              | Grade      |
| ----------------------- | -------------------------------------------------------------------------------------------------------------------------------- | ---------- |
| `.rodata` start         | each object's `.rodata` starts at an 8-byte offset from the image's rodata run; a zero word fills the gap (119 of 127 fills fit) | proven     |
| a literal pooled twice  | GCC keeps one copy of a string per object, so two copies lie in two objects (`"%d"` in `game/00`)                                | proven     |
| PsyQ member             | the 732 SDK units of `config/sdk/library-units.jsonl`                                                                            | proven     |
| recurrence              | a run of bodies, equal after relocations, whose neighbour differs from image to image                                            | recurrence |
| shared next to own code | a body that three or more images link next to code only one image has                                                            | probable   |
| data runs               | data after `.text` used by disjoint function runs, in address order                                                              | probable   |
| `.text`                 | objects are packed at 4 bytes: 5 nop pads in 12,529 gaps, so code alone shows no boundary                                        | none       |

A proven boundary is an interval: after the last function that uses one object's tables and before
the first that uses the next. A boundary inside an interval of several functions goes before the
first function of the next repeated block, else before the first table user; the unit's
`splat.yaml` row records that choice.

| Family          | Images | Functions | Units (proven + recurrence) | With probable | `c` rows today | `.c` files today |
| --------------- | -----: | --------: | --------------------------: | ------------: | -------------: | ---------------: |
| executable      |      1 |       647 |              147 (139 PsyQ) |           153 |            311 |   engine folders |
| `game/00`, `01` |      2 |       701 |                           5 |            26 |            685 |              269 |
| menu and commu  |     13 |     1,104 |                          34 |            80 |            727 |              803 |
| area            |    203 |     3,748 |                         278 |           504 |          3,116 |            4,011 |
| battle          |      5 |       959 |                           8 |            13 |            966 |              977 |
| bmagic          |    124 |     2,470 |                         184 |           254 |            154 |              154 |
| boss            |     35 |       797 |                          37 |            86 |            382 |              771 |
| plchar          |     19 |       576 |                         143 |           143 |             99 |              121 |
| scenario        |     25 |     1,401 |                          96 |           136 |            230 |              329 |

204 images show no boundary and stay one unit each. In `scenario` 22 fills contradict the function
order, so its boundaries count as probable. 159 runs of 48 words or more recur in two or more images
(417 functions): the menu equipment windows of `bate`, `shisu`, `shop` and `start`; the area HUD
banner; the plchar script runner; the bmagic sparkle effect; `Trail_*` in area and scenario. The
world04 images `area176` to `area184` hold identical code, as do `area160`, `163` and `164`; boss,
bmagic, scenario and area pairs that differ only in a table are the same source built twice.

What the bytes never show: a boundary between two objects whose `.rodata` already ends on an 8-byte
offset or that have none, the file names, the order of `static` functions inside a file beyond
link order, and whether a shared run was one object linked into each overlay or a file included into
each.

## Build

The studio's pipeline, as the disc records it, and the target that runs each step here.

| Step                                                              | Here                                                                              | State                                                                                    |
| ----------------------------------------------------------------- | --------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------- |
| compile each unit (GCC 2.7.2, ASPSX, `-O2 -G0`)                   | `tools/cc.py`, one Ninja edge per `c` row                                         | exists                                                                                   |
| link the executable with PsyQ 3.7                                 | `exe+slus_004_22` with the SDK member objects                                     | exists                                                                                   |
| link each overlay at its window, against the executable's symbols | one image per target; `tools/link_symbols.py` provides the executable's addresses | exists                                                                                   |
| write the PS-X EXE and the raw overlay payloads                   | `build/meson/<image>.bin`                                                         | exists                                                                                   |
| pack each EMI from code and assets                                | `archives`: `tools/disc.py pack` runs `bof3 emi pack`, one Ninja edge per archive | exists; assets are the extracted retail entries                                          |
| master the disc                                                   | `bof3 assets import disc` patches a copy of the retail image                      | partial: system area, directories, Form 2 streams and track 2 come from the retail image |
| one assembly file per function of a multi-function `c` row        | `tools/split.py`                                                                  | exists: `build/asm/<image>/<function>.s`, so a draft or `INCLUDE_ASM` sits inside a unit |
| a `c` row named by its path from `src/` (`engine/sound/sound`)    | `tools/split.py`, `tools/bof3/resolve/`                                           | exists: the 758 engine rows use it; `check-tree` rejects a `../` row                     |

The ISO volume (`BREATH_OF_FIRE3`, preparer `CAPCOM CO.,LTD.`) was mastered on 1998-03-26. Every
archive that holds code has that date, and the data-only archives keep older ones (BENEMY
1997-06-16, BGM 1997-07-07, BPLCHAR 1997-10-30, the XA streams 1996-1997): the release run relinked
every program and repacked the archives that carry code, and copied the asset archives as built
before. The EMI packer leaves fixed fill (`0x2E` after the table of contents, `0x5F` after each
payload) and no stamp; files lie in directory order, which is the order of the executable's disc
file table.

## Build stages

The studio built in stages; each is one target, so a change that touches one stage rebuilds that
stage and the ones after it.

| Stage      | Target                                  | Builds                                                              | Size                                       | State                        |
| ---------- | --------------------------------------- | ------------------------------------------------------------------- | ------------------------------------------ | ---------------------------- |
| `engine`   | `meson compile -C build/meson engine`   | the two executable images (`exe+logo`, `exe+slus_004_22`)           | 2 images, 1,224 `.c` files in `src/engine` | exists                       |
| `overlays` | `meson compile -C build/meson overlays` | every overlay image (`emi/...`), each linked against the executable | 426 images, about 6,300 `.c` files         | exists                       |
| `archives` | `meson compile -C build/meson archives` | one EMI archive per file of the disc, from its code and the assets  | 880 archives, 446 of them with code        | exists; needs the game files |
| `disc`     | `meson compile -C build/meson disc`     | the disc image, compared with `config/disc.toml`                    | 1 image                                    | exists; needs the game files |
| `check`    | `meson compile -C build/meson check`    | every image's checksum against retail                               | 428 images                                 | exists; needs the game files |

## Disc round trip

```sh
tools/setup.sh --dev                    # extract the disc into build/disc (once)
BOF3_CC_CACHE=0 meson compile -C build/meson disc
```

`disc` builds every image from C and every archive, writes the archives and both executables into a copy of the disc in `build/disc-rebuild/disc/`,
seals every sector it writes (EDC and parity), and compares the SHA-1 of each whole track and the cue
sheet with `config/disc.toml`, then every extracted file. It prints both hashes of each track. In a
worktree without its own `build/rust`, set `BOF3_CLI` to the `bof3` binary.

Result on `main`: track 1 `5745d9dde965ed0ec673ba071deb762355fa3e1a` and track 2
`d9f92af296360772e62caa4cb276de3fa74f5538`, equal to the Redump image. The rebuilt files cover about
two thirds of track 1; the rest (the 25 system sectors, the directories, the four STR and XA streams,
the 150 lead-out sectors) and track 2 are copied from the retail image. A disc mastered from nothing
needs an ISO writer that lays files in directory order with the retail dates, the licence sectors,
the Form 2 streams and the stray parity of LBA 188323; that is not built.

## File names

A file is named for what it holds, in lower snake case, two or three words, with no address, offset
or image id except where nothing better is known. The image folder (`area047/13`) keeps the id, so
the file need not repeat it.

| File                                                               | Name                                                                                                                                                                                                                                                                                                                                                                                                                      |
| ------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| an overlay's main unit                                             | what the overlay is, where the wiki identifies it with certainty: a place (`mcneil.c`), a spell by the ability name in the wiki's ability-to-module table (`inferno.c`, `thundr_strike.c`) when every ability of the module carries that one name; a module several abilities share, the placeholder `Noting` and a module the table lacks stay `<archive>_<slot>.c`; the data rows take the unit's name (`inferno_data`) |
| the overlay's header block                                         | `overlay_header.c`: the module id word at the image's first byte, its own row and object, in every family                                                                                                                                                                                                                                                                                                                 |
| data after the last function                                       | in the unit that owns it, as a file-scope table after the bodies, with a `.data` row of the unit's name after the `c` row (`area030_05`); a file of its own only where the retail layout forbids it                                                                                                                                                                                                                       |
| a data table or tail with no function in its file                  | its subject when a reader names it (`fishing_anchors.c`, `fairy_village_rewards.c`), else the area tail is an asset row (`<archive>_<slot>_payload`, [data](layout.md#code-side-data-and-asset-data)) with no file; a file never carries its address                                                                                                                                                                      |
| `<unit>_data.c`                                                    | only where the unit's data sits in two or more chunks of the image, or the unit also owns a row of that kind: the linker places one object's section at its first row, so folding would move the second chunk                                                                                                                                                                                                             |
| a generic suffix (`_steps`, `_modes`, `_tasks`) or a number (`_2`) | the subject: `shop.c`, `master.c`, `scene_frame.c` (every scenario image), `actor_wander.c`, `game_personal_requests.c`; a PsyQ routine keeps its SDK name (`stup2.c`)                                                                                                                                                                                                                                                    |
| a one-function unit                                                | the function's name in lower snake case, with a leading `Get` and the `Run` of `Ops` dropped: `item_record.c`, `script_ops_flow.c`; its data files take `<unit>_data[_n]`                                                                                                                                                                                                                                                 |
| a function file a unit includes                                    | inlined into the unit where its tag is the module's (`sound.c` holds the `SND_` bodies, `emi.c` the `EMI_` ones); a body with another module's tag keeps a file of its own in that module's folder (`cd_update.c`)                                                                                                                                                                                                        |

### Handler tables beside their unit

A run of tables that sits in one piece beside the unit defining its handlers (after its text, or before it in a
bmagic image) is one `.data` row named for the unit, and the tables are file-scope definitions at the end of the
unit's file. Where the run follows the text in a second segment, the overlay header takes its own segment and
`main` takes `section_order: [.rodata, .text, .data, .bss]`, so the unit's `.data` lands at the run (`area049/13`).
A run split by `bin` rows, or beside a unit that already owns a `.data` or `.rodata` row, stays one data file per
run until the rows between them are tables.

## Splat rows

A `c` row names a unit, never a function. A unit's tables are one `.rodata` row at their first
address, its fill a row of its own. An image's rows shrink from one per function to one per unit (6,676 `c`
rows to about 1,000 to 1,400). A draft or `INCLUDE_ASM` function stays inside its unit: the split
writes `<function>.s` for each function of a row, and `tools/match.sh` compiles only the measured draft as C.

## Matched state

`MATCH` markers stay on each function, so a merge moves markers and never adds or drops one.
`tools/check_matches.py` compares MATCH functions per image by address, so a move between files
passes; `tools/check_markers.py` checks each definition; `report.json` counts functions from the
symbols of each image, not files. A unit PR changes no address, no marker and no byte.

## Rules and checks the migration changes

| Place                                                                | Today                                                                                          | After                                                                                                       |
| -------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------- |
| [layout: files](layout.md#files)                                     | one function per file is the default; a `.c` file claims no original source                    | one unit per evidenced object; this page holds the evidence                                                 |
| [layout: translation units](layout.md#translation-units-of-an-image) | the unit file includes the function files                                                      | the unit file holds the bodies                                                                              |
| [layout: engine modules](layout.md#engine-modules)                   | designed modules; `INCLUDE_ASM` stays out of a unit                                            | module units at proven edges, drafts inside                                                                 |
| [matching](matching.md#a-function-in-a-file-with-other-functions)    | split a unit to place a jump table                                                             | the unit's `.rodata` row holds every table                                                                  |
| `.agents/workflow.re.yml`                                            | `at_match`: keep the function in its file; `at_100`: module units; a naming lane moves no file | units are written before matching ends; a rename edits no row                                               |
| match brief, Never list                                              | no `splat.yaml` edit                                                                           | unit rows change only in a unit PR                                                                          |
| `tools/check_sources.py`, `check-tree`                               | count rows and wrappers                                                                        | unchanged: bodies in a unit are named sources                                                               |
| `tools/quality.py`                                                   | sums metrics over touched files                                                                | unchanged: a moved body nets to zero                                                                        |
| `tools/check_kept.py`, `order_check.py`                              | by name; functions in address order per file                                                   | unchanged                                                                                                   |
| `tools/symbol.py rename`                                             | moves the unit file and edits the row that carry the symbol's name                             | a unit that holds other functions keeps its file and row; only the definition, uses and symbol table change |

## Migration

Each PR converts whole images: `git mv` the first function file to the unit name, append the other
bodies in address order, delete the thin wrappers and the merged files, replace the rows. The proof is
`BOF3_CC_CACHE=0` `check-<image>` for every touched image, `tools/check_markers.py`,
`tools/check_matches.py public/main` and the full `pre-push`; no `Match-Removed`, `Kept-Removed` or
`Quality-Allowed` line.

| Order | Images                                                            | Today (files)              | After (about) |
| ----- | ----------------------------------------------------------------- | -------------------------- | ------------- |
| 1     | boss (35, no draft)                                               | 771                        | 120           |
| 2     | scenario without drafts (19), `batl_end`, `batl_ovr`              | 300                        | 130           |
| 3     | area without drafts (177), 30 images per PR                       | 3,500                      | 900           |
| 4     | images with drafts: area (26), menu (13), battle (2), bmagic (10) | 1,800                      | 500           |
| 5     | `game/00`, then the executable, one engine module per PR          | 269 and the engine folders | 160           |

Boss is done: 34 of its 35 images show no proven boundary (only data-cluster edges, which no rule
cuts at), so each is one `<archive>_<slot>.c`; `boss004/13` has three units at proven fill words.
A one-unit image's file takes that name everywhere.

Scenario and `plchar` follow the same rule. Scenario folds at proven fill words and leaves probable
edges alone; `sce10eff` keeps three files because its `.data` lies in two runs, which one object
cannot hold, and no function boundary is proven. `plchar` folds at its recurrence edges, so its
`.c` count rises (121 to 162) while each image gets one file per object. `commu00` has two `.text`
runs and so at least two objects, but no boundary between them is proven; its 68 files stay. A
split of `commu02` at its one recurrence edge and of `commu05` at its duplicate string moved bytes,
so both stay as they are until the edge is placed inside its interval.

Area and battle magic images fold the same way. A run that recurs in other images after relocations
is its own unit and takes one name in every image: `area_screen`, `area_screen_slide`,
`area_screen_update`, `area_flock`, `area_camera`, `area_palette_fades`, `area_advance_countdown`,
`area_scene_init_actor` (area), `effect_brighten_palette`, `effect_sparkle_fade`, `effect_sparkle`,
`bmagic_alloc_effect`, `bmagic_ring_band`, `bmagic_ring_disc`, `bmagic_fire_shadow`,
`bmagic_vitalize_actor`, `effect_draw_textured_quad` (battle magic). The first unit of an image is
`<archive>_<slot>.c`. A function that needs `FAKE_DECL_SELF_VOLATILE` is its own unit, because the
define is per unit; `area099/13` is the example. An image whose draft row names a function file
(`magic060/00`, `func_801EFCE8`) keeps that file until the draft is matched.

Menu and battle overlays fold by role. A unit takes the name of what its functions do (`menu_save_slots`,
`battle_round_end`); its `.rodata` and `.data` rows take the unit's name, and a data table that the
draft measurement must still see stays in its own `<unit>_data.c`, since `tools/match.sh` does not
cover a draft whose data its own unit defines. The window kit that recurs in the menu overlays is one
name in every image: `menu_windows`, `menu_equip_windows`, `menu_inventory_windows`. A function that
declares a global at another width than its image header, or that defines a macro before the header
include (`TASK_VOLATILE`, `FAKE_DECL_SELF_VOLATILE`), either spells the declaration through a one-line
macro in its unit or is its own unit. A header that holds a function body keeps the position of that
function in its unit, because the include sets the link order.

The engine (`game/00` and the executable) folds by owner: a unit sits in the folder its functions'
prefix names and takes the name of what they do (`actor_toss`, `game_update`, `area_cell_tiles`); its
`.data` files are `<unit>_data[_n]` in the image folder and its `.rodata` rows take the unit's path.
A unit never crosses a `data_N` segment or a `.text` segment break of the layout, because each
`data_N` is one retail object and the link keys an object by its first row. These stay their own
unit:

- a function with a `section_placements` row in `target.toml` (the link keys the placement by the
  function's own unit name; folding it drops its jump table);
- a function with a second entry point inside its asm file (`func_801642CC`, `LZ77_CopyBytes` in
  `lz77_decode`): the per-function split cuts at the inner label and shortens the image;
- a draft whose call needs the header's old-style declaration (`func_801B6674` calls
  `func_801B6470` with arguments);
- the functions of a second `.text` segment whose `check-matches` rows disappear in a unit
  (`Camera_SetEncounter` and its four `func_801C7...` neighbours).
- `Item_GetRecord`, `Item_GetEquipability`, `Item_GetFlags`, `Item_GetDescription` and `Item_CanEquip`:
  a 4-byte zero fill separates each one's `.rodata` table from the next (`D_80149F3C`, `D_80149F54`,
  `D_80149F6C`, `D_80149F84`), the 8-byte object start, so each is its own object; one unit packs
  the tables without the fills and the image no longer matches;
- `func_800ADD44` in `battle/15` (address `0x800ADD44` is inside the image, which loads at
  `0x80096800`): it defines `FAKE_DECL_SELF_VOLATILE`, which is per unit;
- `sound` and `emi`: each is already one unit whose body includes functions of other modules
  (`Actor_PlayCueByDistance`, `CD_OnSync`), so a fold puts functions with another module's tag in the
  module's folder and the `check-names` folder tag rejects it.

## Data storage form

A table takes the storage form the compiled bytes show, decided per case and proven by the image
bytes. Text is written as text (string literals, `\xNN` only for glyph codes) in every form.

| Retail shows                                                      | Source form                                                                   |
| ----------------------------------------------------------------- | ----------------------------------------------------------------------------- |
| a constant object copied to the stack, then only the copy is read | a local array or struct with an initialiser in its one reader                 |
| bytes read in place from read-only data                           | a string literal at the use, or a `const` table (`static const` for one unit) |
| bytes read in place from writable data                            | a file-scope initialised array or global (`static` for one unit)              |
| bytes written before they are read, in zero-filled memory         | an uninitialised global or `static`                                           |
| several units read the same bytes                                 | one global declared in the owning header                                      |

`Menu_DrawButtonCaption` (`menu_config_window.c`) is the first form: its `captions[8][3]` is
copied to the stack and read only there.

A group of globals is declared as one record only when the code shows one object (a shared base
register, a stride, a block copy or a passed address) and the retail addressing survives: GCC 2.7.2
shares one `lui` across the members of a record, where separate symbols get one each, so a regroup
can change matched bytes. Where it does, the group stays loose: the EMI ring and stream loader names,
the XA block and the `g_UITitle*` words
(`config/attempts/polish+records-1228-palette-owner.jsonl`), and the message-state words
(`config/attempts.jsonl`, `exe/slus_004_22@0x80151D8C`).

## Splitting a unit

A unit splits where the retail layout shows an object boundary, never where the names differ:

- Its functions are contiguous in address order and no other unit interleaves with them. A proposal
  whose groups alternate by address stays one unit.
- The boundary lies after the last user of one object's `.rodata` table and before the first user of
  the next; with no table in between it goes before the first function of the next repeated block,
  or where the callers change owner.
- A jump-table `.rodata` row takes the name of the unit whose function uses it; a `.data` row follows
  the unit that reads it, and a table of the other half is its own row (`menu_load_game_data`).
- A shared `.inc.c` (`SAVE_DrawSlots.inc.c`) keeps its include position, so it sits in the unit that
  holds the functions around it.
- A `bin` row that holds several tables is one row per table, cut at each data symbol at a 4-byte
  address; a row with only an address name takes `<archive>_<slot>_data[_n]`, never an address.
- The unit file includes only the headers its functions need, and a `c` row sits at the first
  function's offset.

An `#undef` of a header macro at the end of a function file is dropped when the file joins a unit,
and a relative include of a moved file is rewritten from `src/`.

Files counted include data files and headers. bmagic and plchar already hold one or a few units
per image.

## Contributor path

After the migration a function lives in the unit of its image: `rg -n 'Area_RunMode|Name' src`
finds it, or the image folder's `splat.yaml` row whose offset precedes it. The tree keeps its depth:

```text
src/engine/<system>/<module>.c, <module>.h     the executable and game/00, one unit per module
src/overlays/<group>/<archive>/<slot>/          one image: <archive>_<slot>.h, its units, its data file
src/overlays/<group>/shared/<name>.h            a body or run several images of one group link
src/shared/<name>.h                             a body several groups link
```

What goes: 1,050 thin wrapper files, about 5,500 per-function `c` rows, and
about 5,000 one-function files. What stays: one header per image and per module, the 494 shared
shared `.inc.c` bodies (fewer, as a recurring run becomes one file).

From clone to a matching build today, with the manual or slow steps:

| Step                                                        | Cost                                                                                         |
| ----------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| `git clone` the workspace, `make init-game`                 | quick                                                                                        |
| install the host tools `make doctor` lists                  | manual: 13 tools, `clang-format` 23.1.5 and `dprint` 0.64.3 pinned                           |
| put the CUE and two BIN tracks in `decomp/inputs/external/` | manual                                                                                       |
| `tools/setup.sh --dev`                                      | slow: downloads the compiler, binutils and PsyQ, builds `bof3` with Cargo, extracts the disc |
| `meson setup build/meson`                                   | slow: splits 428 images at configure time                                                    |
| `meson compile -C build/meson check`                        | the build                                                                                    |

Removals that shorten it: the per-function rows (the configure split writes one row per unit), the
thin wrappers, and the `BOF3_CLI` export in a worktree (`tools/disc.py` can find the `bof3` of the
checkout the worktree links to).

## Port seams

Where the game touches the PlayStation today, counted over `src/` (calls by name for PsyQ, tokens
for the rest):

| Family                    | PsyQ calls (libgpu, libgte, libapi, libcd, libsnd, libspu, libetc, libcard, libc) | GTE macros | scratchpad and task cell | primitives and OT | address literals |
| ------------------------- | --------------------------------------------------------------------------------- | ---------: | -----------------------: | ----------------: | ---------------: |
| engine                    | 121, 88, 47, 40, 77, 8, 16, 3, 11                                                 |         44 |                    3,352 |               266 |              231 |
| area                      | 681, 606, 1, 0, 0, 0, 0, 0, 91                                                    |          9 |                    6,633 |             1,343 |               97 |
| bmagic                    | 756, 2,099, 0, 1, 0, 0, 0, 0, 150                                                 |          6 |                   14,392 |             1,800 |                2 |
| scenario                  | 212, 232, 0, 0, 6, 4, 0, 0, 50                                                    |          0 |                    2,339 |               388 |               12 |
| battle                    | 84, 9, 0, 0, 1, 0, 0, 0, 47                                                       |          0 |                      779 |               124 |              191 |
| menu                      | 92, 20, 29, 0, 10, 0, 1, 4, 38                                                    |          0 |                       51 |               149 |               27 |
| boss, plchar, commu, logo | small                                                                             |          0 |                    1,257 |               185 |               39 |

Overlays call libgpu and libgte directly and never the CD, SPU or pad: those sit behind the engine
modules (`cd`, `sound`, `input/pad`, `emi/loader`). So the seams are the PsyQ headers in
`include/psyq/` (a port supplies the same functions), the scratchpad cell `g_Self` in
`include/psx/mem.h` (a port makes it a variable), the EMI loader and the fixed overlay windows (a
port links every overlay into one program, so same-address `func_<ADDR>` names in different images
must become `static` or carry the image), and the format headers with their 188 `ASSERT_SIZE` lines
(little-endian, natural packing; records loaded from the disc that hold RAM addresses need a
translation step). Choices that make a port harder: open-coding an SDK macro where the macro matches,
copying engine code into an overlay unit instead of calling it, retail addresses in C, and a global
where the unit evidence allows `static`.
