# Where the source comes from

The public repositories have separate Git roots and share earlier work. The November 3 import
of this repository contains the same 7,990 C files under `src/` as the final archived
`rebof3-simple` tree, at the same paths. That archive records contributions by both Raúl Correia
and `loopyd`. A new commit history cannot establish an independent rewrite.

The [battle comparison](#battle-source-comparison) finds 16 nonempty bodies with matching
normalized text in the November import. At [`e2dce54c7a`](https://github.com/raulcorreia7/bof3-decomp/commit/e2dce54c7a1ca2986ae691992fd1c00e787ddbe2), only 11 empty bodies still match
in the two overlays examined. These results concern source text. They do not assign authorship
or settle the scope of permission to publish.

## Which histories share files?

Solid arrows follow Git history. Dotted arrows compare snapshots across different histories.
Counts on dotted arrows require the same path and Git blob ID under `src/` with a `.c` suffix.

```mermaid
flowchart TD
    A["Archive, July 22"] --> B["Archive, July 31"]
    C["External history, July 22"] --> D["External history, July 31"]
    A -. "541 identical files" .-> C
    B -. "698 identical files" .-> D
    B --> E["Archive tip, November 3"]
    D --> F["loopyd/bof3-decompilation"]
    E -. "7,990 identical files" .-> G["Public import, November 3"]
    G --> H["raulcorreia7/bof3-decomp"]
```

The July 22 pair is `e798ccf461aa` and [`483c157ea4`](https://github.com/loopyd/bof3-decompilation/commit/483c157ea44f18ad3e917752a56e17ecb32483c5). All 541 source files agree.
The July 31 pair is `46bdbac85bd1` and [`e8b6469a31`](https://github.com/loopyd/bof3-decompilation/commit/e8b6469a31c838a3d5a5214c9487410699f7d4fb), both authored at
`2026-07-31T18:07:11Z`. Each has 703 source files. Five differ.
The archive tip `55411c0123e7` and public root [`71e5d7db26`](https://github.com/raulcorreia7/bof3-decomp/commit/71e5d7db26fd9402633f5267de52a712a3032e0a) agree on 9,226 of
9,245 regular files, including all 935 C files under the two battle directories.
The root adds 253,765 lines across 9,262 Git entries including links and submodules.

## History census

The January 2, 2027 audit covers **21,606 distinct commit IDs** reachable from the nine
repositories' branch and tag tips. It checks each commit's parents, tree, author, committer,
timestamps, subject and changed paths against its first parent, including merges and roots.
It excludes deleted or unreachable objects and GitHub's synthetic pull request refs.
The two pull requests below have separate diff checks.

Dates use UTC. GitHub's `created_at` dates the repository record. Git author dates can precede
that record or differ from the committer date. Neither field proves when a repository first
became public. The branch column counts every ancestor of the pinned tip. The union counts
distinct commits across refs within that repository. Rows use `main` unless marked `dev`.

| Repository                                                         | GitHub creation      | Branch | Union | Root author date and ID                                                                                                           | Tip author date and ID                                                                                                            |
| ------------------------------------------------------------------ | -------------------- | ------ | ----- | --------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------- |
| `rebof3`                                                           | 2025-10-22T05:35:48Z | 118    | 332   | 2026-03-24T14:00:18Z `8539bd4e0094`                                                                                               | 2026-03-27T23:22:42Z `e6d377e77c0d`                                                                                               |
| `rebof3 dev`                                                       | same                 | 325    | 332   | 2026-03-24T14:00:18Z `8539bd4e0094`                                                                                               | 2026-04-17T10:27:26Z `43f699838a7e`                                                                                               |
| `xbof3`                                                            | 2026-03-28T02:56:31Z | 8      | 8     | 2026-03-28T02:31:45Z `1e23637e2959`                                                                                               | 2026-03-28T03:09:36Z `14a84a9bbe4b`                                                                                               |
| `emi-ex`                                                           | 2026-08-07T22:01:24Z | 43     | 88    | 2025-10-22T01:54:55Z `7c99b33239ab`                                                                                               | 2026-10-16T00:24:21Z `b8d1474942e6`                                                                                               |
| `emi-ex-v2`                                                        | 2026-04-12T13:24:35Z | 7      | 7     | 2026-04-12T13:09:49Z `fea31a911c1a`                                                                                               | 2026-04-12T13:57:28Z `c5a713d7f419`                                                                                               |
| `rebof3-disk`                                                      | 2026-08-07T22:01:21Z | 24     | 41    | 2026-03-24T22:15:30Z `81585685bda5`                                                                                               | 2026-10-15T20:04:22Z `d8a8a4a1cb13`                                                                                               |
| `bof3-ghidra`                                                      | 2026-08-07T22:01:27Z | 40     | 74    | 2026-03-28T07:20:19Z `3a91b62e3d6c`                                                                                               | 2026-10-09T01:57:45Z `6c507373e3b5`                                                                                               |
| `rebof3-simple`                                                    | 2026-10-29T18:57:58Z | 10311  | 10311 | 2026-04-17T01:22:58Z `e6290165b731`                                                                                               | 2026-11-03T20:52:36Z `55411c0123e7`                                                                                               |
| [bof3-decompilation](https://github.com/loopyd/bof3-decompilation) | 2026-07-31T18:23:01Z | 3931   | 4941  | 2026-04-17T01:22:58Z [`45177ad278`](https://github.com/loopyd/bof3-decompilation/commit/45177ad2782cab94430c2792d5e8c5b0267b6e7b) | 2026-12-31T10:02:04Z [`8808474549`](https://github.com/loopyd/bof3-decompilation/commit/880847454920c62fc80d34962663eb1aeec33052) |
| [bof3-decomp](https://github.com/raulcorreia7/bof3-decomp)         | 2026-11-03T20:56:16Z | 5530   | 5804  | 2026-11-03T21:11:22Z [`71e5d7db26`](https://github.com/raulcorreia7/bof3-decomp/commit/71e5d7db26fd9402633f5267de52a712a3032e0a)  | 2027-01-02T01:18:15Z [`e2dce54c7a`](https://github.com/raulcorreia7/bof3-decomp/commit/e2dce54c7a1ca2986ae691992fd1c00e787ddbe2)  |

The first seven repositories, through `rebof3-simple`, are
access-restricted historical archives. Their counts are maintainer observations. Readers
with access can check the IDs and query `GET /repos/raulcorreia7/{repository}`.
Public records are available for [this repository](https://api.github.com/repos/raulcorreia7/bof3-decomp)
and [the external project](https://api.github.com/repos/loopyd/bof3-decompilation).
The two `rebof3` branches share 111 commits. Their counts overlap.

### The first 324 commits

In the external project's linear history, [`45177ad278`](https://github.com/loopyd/bof3-decompilation/commit/45177ad2782cab94430c2792d5e8c5b0267b6e7b) is commit 1.
[`483c157ea4`](https://github.com/loopyd/bof3-decompilation/commit/483c157ea44f18ad3e917752a56e17ecb32483c5) is commit 324 at `2026-07-22T20:14:39Z`. Git records 310 as
`Raúl Correia` and 14 as `Raul Correia`. The latter 14 fall in April.
The tree has 924 regular files, seven submodule entries, 541 C files under `src/`,
33 headers under `include/`, 27 files under `docs/`, 75 under `config/` and 138 under `tools/`.
Commit 325, [`5f5d15f1da`](https://github.com/loopyd/bof3-decompilation/commit/5f5d15f1da80ba61d342a60c29790957a81e95b7) at `2026-07-23T03:30:55Z`, adds project configuration.
[`dde9e4c7be`](https://github.com/loopyd/bof3-decompilation/commit/dde9e4c7be1dcd7997c6f2dc102b540be86c545b) at `07:48:56Z` that day records a function match.

The archive has **319** Correia author records before July 23, ending by author time at
`e798ccf461aa`. Its earliest `loopyd` author date is `f64aa6f927f3` at `2026-07-23T03:30:55Z`.
The corresponding committer date is `2026-08-01T12:44:29Z`. The two histories share
no commit IDs. The 324 count applies to the external history alone.

From July 23 through July 31 UTC, the archive records 220 commits by `loopyd` and six by
Correia. The external history records 231 by `loopyd`, including 218 through [`e8b6469a31`](https://github.com/loopyd/bof3-decompilation/commit/e8b6469a31c838a3d5a5214c9487410699f7d4fb)
and 13 more through [`139b863ff6`](https://github.com/loopyd/bof3-decompilation/commit/139b863ff63282dfeb7c7956af8ae5b747a476b8). The earlier cutoff has 1,200 regular files and ten
submodule entries. The end-of-day tree has 1,224 regular files.

The August 7 archive message at `159e9edef2fe` (`23:51:33Z`) describes dropping `.pi/`.
That path has no log entries in the retained archive. The external tree records 12 paths
there at commit 325. `4943660862e2` (`23:54:04Z`) removes 62 paths from
`tools/c/psx-audio/` and records an audio extraction. Neither the November public root
nor the audited main tree contains a `.pi` or `psx-audio` directory.

### Monthly author counts

The chart counts all authors per branch from April 2026 through January 2027.
The archive peaks in October, this repository in November and the external project in November.
The lines follow the order in the key below.

```mermaid
xychart-beta
    title "Commits by UTC author month"
    x-axis [Apr, May, Jun, Jul, Aug, Sep, Oct, Nov, Dec, Jan]
    y-axis "Commits" 0 --> 8000
    line [30, 12, 0, 503, 390, 1345, 7625, 406, 0, 0]
    line [30, 12, 0, 513, 516, 215, 577, 1338, 730, 0]
    line [0, 0, 0, 0, 0, 0, 0, 4743, 779, 8]
```

1. `rebof3-simple` records 10,091 Correia commits and 220 by `loopyd`.
2. `bof3-decompilation` records 324 Correia commits and 3,607 by `loopyd`.
3. `bof3-decomp` records 5,365 by Correia, 123 by Kevin Kline, 22 by `masentow`,
   14 by `landonhobbs9-bit` and six by Dependabot. No author field reads `loopyd`.

R groups `Raúl Correia`, `Raul Correia` and `raulcorreia7`. Two October archive commits use
the accented spelling and the other 10,089 use the handle. L denotes `loopyd`. S and V
distinguish the other author strings with initials RMS and DG. This distinguishes Git
labels even where they may represent the same account.

K denotes Kevin Kline, M `masentow`, H `landonhobbs9-bit`, G GlitchedDragon and Y Yutenko.
D, C and A denote the Dependabot, Copilot SWE agent and GitHub Actions bot labels.
Omitted months and authors count as zero. A merge counts once under its recorded author.

| History            | Month   | Author counts               | Total |
| ------------------ | ------- | --------------------------- | ----- |
| rebof3             | 2026-03 | R 99, L 19                  | 118   |
| rebof3 dev         | 2026-03 | R 146, L 66, S 1            | 213   |
| rebof3 dev         | 2026-04 | R 84, L 28                  | 112   |
| xbof3              | 2026-03 | R 8                         | 8     |
| emi-ex             | 2025-10 | R 12, L 4, S 2, G 1, V 1    | 20    |
| emi-ex             | 2026-03 | R 4                         | 4     |
| emi-ex             | 2026-04 | L 3                         | 3     |
| emi-ex             | 2026-09 | R 3                         | 3     |
| emi-ex             | 2026-10 | R 13                        | 13    |
| emi-ex-v2          | 2026-04 | R 7                         | 7     |
| rebof3-disk        | 2026-03 | R 2, L 9, S 2, C 2, Y 1     | 16    |
| rebof3-disk        | 2026-09 | R 2                         | 2     |
| rebof3-disk        | 2026-10 | R 6                         | 6     |
| bof3-ghidra        | 2026-03 | L 16, S 1                   | 17    |
| bof3-ghidra        | 2026-04 | R 1, L 14                   | 15    |
| bof3-ghidra        | 2026-05 | R 1                         | 1     |
| bof3-ghidra        | 2026-08 | R 2                         | 2     |
| bof3-ghidra        | 2026-09 | R 1                         | 1     |
| bof3-ghidra        | 2026-10 | R 4                         | 4     |
| rebof3-simple      | 2026-04 | R 30                        | 30    |
| rebof3-simple      | 2026-05 | R 12                        | 12    |
| rebof3-simple      | 2026-07 | R 283, L 220                | 503   |
| rebof3-simple      | 2026-08 | R 390                       | 390   |
| rebof3-simple      | 2026-09 | R 1345                      | 1345  |
| rebof3-simple      | 2026-10 | R 7625                      | 7625  |
| rebof3-simple      | 2026-11 | R 406                       | 406   |
| bof3-decompilation | 2026-04 | R 30                        | 30    |
| bof3-decompilation | 2026-05 | R 12                        | 12    |
| bof3-decompilation | 2026-07 | R 282, L 231                | 513   |
| bof3-decompilation | 2026-08 | L 516                       | 516   |
| bof3-decompilation | 2026-09 | L 215                       | 215   |
| bof3-decompilation | 2026-10 | L 577                       | 577   |
| bof3-decompilation | 2026-11 | L 1338                      | 1338  |
| bof3-decompilation | 2026-12 | L 730                       | 730   |
| bof3-decomp        | 2026-11 | R 4621, K 121, M 1          | 4743  |
| bof3-decomp        | 2026-12 | R 741, K 2, M 21, H 14, D 1 | 779   |
| bof3-decomp        | 2027-01 | R 3, D 5                    | 8     |

The remaining refs add the following commits beyond each repository's `main`.
The `rebof3` rows here already include the `dev` commits absent from `main`.
The external project's 1,010 additional commits belong to [the publication branch](https://github.com/loopyd/bof3-decompilation/tree/ea9584ab).
The 274 additional commits here include 273 reachable from [`2e0874a684`](https://github.com/raulcorreia7/bof3-decomp/commit/2e0874a6840f09a3c452e6a678c92251e02e3948) outside main
and one additional topic commit at [`e9e0deefcd`](https://github.com/raulcorreia7/bof3-decomp/commit/e9e0deefcd8a3d7ef2360bfb5d16bb539e802701).

| Outside main       | Month   | Author counts            | Total |
| ------------------ | ------- | ------------------------ | ----- |
| rebof3             | 2026-03 | R 47, L 54, S 1          | 102   |
| rebof3             | 2026-04 | R 84, L 28               | 112   |
| emi-ex             | 2025-10 | R 19, L 4, S 4, G 1, V 1 | 29    |
| emi-ex             | 2026-03 | R 6, L 8, S 1            | 15    |
| emi-ex             | 2026-04 | R 1                      | 1     |
| rebof3-disk        | 2026-03 | R 2, L 9, S 2, C 2, Y 1  | 16    |
| rebof3-disk        | 2026-04 | R 1                      | 1     |
| bof3-ghidra        | 2026-03 | L 16, S 1                | 17    |
| bof3-ghidra        | 2026-04 | R 3, L 14                | 17    |
| bof3-decompilation | 2026-11 | L 919                    | 919   |
| bof3-decompilation | 2026-12 | L 6, A 85                | 91    |
| bof3-decomp        | 2026-12 | R 268                    | 268   |
| bof3-decomp        | 2027-01 | R 6                      | 6     |

## Battle source comparison

**No nonempty full body matches the audited main tree after normalization.**
The November import gives a different result. Fourteen of its 16 nonempty matches already
exist before the July collaboration window. Two need separate treatment.

The comparison starts with the [July 22 baseline](https://github.com/loopyd/bof3-decompilation/tree/483c157ea44f18ad3e917752a56e17ecb32483c5/src/emi/battle/battle)
and ends at [July 31, 23:56:48 UTC](https://github.com/loopyd/bof3-decompilation/tree/139b863ff63282dfeb7c7956af8ae5b747a476b8/src/emi/battle/battle).
Of the 231 commits in this interval, 154 touch C paths in `battle/03` or `battle/15`.
The [range diff](https://github.com/loopyd/bof3-decompilation/compare/483c157ea4...139b863ff6) covers 222 C files,
2,118 added lines and 42 removed lines in those directories. Each contains one
`symbols.c` without function definitions.

| Measure                                                                  |  03 |  15 | Total |
| ------------------------------------------------------------------------ | --: | --: | ----: |
| Changed C paths                                                          |  89 | 133 |   222 |
| Distinct path and post-change blob pairs                                 | 146 | 209 |   355 |
| Address files                                                            |  88 | 132 |   220 |
| Direct C definitions                                                     |  88 | 126 |   214 |
| Panel macro invocations                                                  |   0 |   6 |     6 |
| New direct definitions since July 22                                     |  66 |  69 |   135 |
| Existing direct bodies with changed normalized text                      |   2 |  11 |    13 |
| Existing direct bodies with unchanged normalized text                    |  20 |  46 |    66 |
| Nonempty direct bodies matching November 3                               |   2 |  14 |    16 |
| Direct bodies matching current main, all empty                           |   8 |   3 |    11 |
| Nonempty direct bodies matching current main                             |   0 |   0 |     0 |
| Direct bodies sharing a trimmed line of at least 16 characters with main |   3 |   8 |    11 |
| Whole July C files identical to a main C file under `src/`               |   0 |   0 |     0 |

At the earlier July 31 cutoff [`e8b6469a31`](https://github.com/loopyd/bof3-decompilation/commit/e8b6469a31c838a3d5a5214c9487410699f7d4fb), the same paths contain 78 and 126 direct
definitions. All 204 files agree byte for byte with their archive counterparts at
`46bdbac85bd1`. Ten more definitions in 03 follow the cutoff. The archive's November tip
and the public root share all 935 C files in those directories, so the following root
comparisons apply to both trees.

- At `03@801E6088`, [`b37d53ee47`](https://github.com/loopyd/bof3-decompilation/commit/b37d53ee47c885305606806b6e60c8b0acb99c5d) and [`e173a98402`](https://github.com/loopyd/bof3-decompilation/commit/e173a98402459ce1ebce1f8c8ebdf85fc3afbe3f) record edits on July 29 and 30 UTC.
  The archive records corresponding edits at `69fb9d10d8d9` and `883a3f4a8b23`.
  The [July file](https://github.com/loopyd/bof3-decompilation/blob/139b863ff63282dfeb7c7956af8ae5b747a476b8/src/emi/battle/battle/03/func_801E6088.c)
  and [November file](https://github.com/raulcorreia7/bof3-decomp/blob/71e5d7db26fd9402633f5267de52a712a3032e0a/src/overlays/battle/battle/03/func_801E6088.c)
  share all 30 normalized body elements. The raw bodies differ. The current function is `Battle_HoldDamageNumber`.
- At `03@801E1AE4`, [`5889142896`](https://github.com/loopyd/bof3-decompilation/commit/58891428965797419b891436bdd62dc7ddf479c2) follows the cutoff at `2026-07-31T22:48:26Z`.
  The [November body](https://github.com/raulcorreia7/bof3-decomp/blob/71e5d7db26fd9402633f5267de52a712a3032e0a/src/overlays/battle/battle/03/func_801E1AE4.c)
  matches even before normalization. It is a 24-byte, six-element wrapper. Its brevity
  limits what the match can establish. The current function is `Battle_PartyStepAnim`.
- The 14 earlier bodies in 15 have six or seven elements. Their addresses are
  `8009E1E0`, `8009E7C4`, `8009E7E4`, `8009E804`, `8009E824`, `8009EF08`, `8009F258`,
  `8009F864`, `8009F978`, `8009F998`, `800AD67C`, `800AD9AC`, `800ADCA4` and `800ADF9C`.
- The 11 empty bodies occur at `801DEFDC`, `801E1ADC`, `801E1B5C`, `801E52E8`, `801E5AEC`,
  `801E9530`, `801EA76C`, `801EAB64` in 03 and `8009FFF8`, `800ABC28`, `800B20CC` in 15.
  Each already has an empty body on July 22.

### How to repeat the comparison

1. Walk the range above with `git diff-tree -r` against each parent. Collect distinct
   path and blob pairs for both directories. Compare each `func_XXXXXXXX.c` by overlay
   and hexadecimal address with the [current manifest](https://github.com/raulcorreia7/bof3-decomp/blob/e2dce54c7a1ca2986ae691992fd1c00e787ddbe2/exports/port_manifest.json).
   Use the name in each image's `funcs` array to locate the body in
   [03](../src/overlays/battle/battle/03) or [15](../src/overlays/battle/battle/15).
   Follow [the shared panel definition](../src/shared/UI_PanelSlideLeft.inc.c) at `800B254C`.
2. Parse direct definitions with tree-sitter 0.27.0 and tree-sitter-c 0.24.2.
   Blank the `NO_SIBLING_CALLS` annotation for parsing. Compare the compound statement,
   including its braces, independently of the signature. For the November import,
   also search all `src/` C definitions and confirm the same-address matches.
3. Strip block and line comments. Match identifiers, hex integers, decimal digit runs
   and individual remaining non-whitespace characters, in that order. The exact pattern
   is `[A-Za-z_]\w*|0[xX][a-fA-F0-9]+|\d+|[^\s]` on bytes. Keep names and numbers.
   Compare whole sequences and contiguous 20-element windows. For the line check,
   strip comments and trim each line without changing internal spacing.
4. Check the six panel macros separately at `800B2218`, `800B22AC`, `800B23B8`,
   `800B23F8`, `800B250C` and `800B326C`. Preprocess each invocation with the
   [panel header](https://github.com/loopyd/bof3-decompilation/blob/139b863ff63282dfeb7c7956af8ae5b747a476b8/include/ui/panel_task.h) and includes removed.
   All six expansions match their July 22 versions. None matches the November or
   current body. No July 31 body, direct or expanded, shares a 20-element run with
   its current counterpart.

The headline counts use the July 31 endpoint. Checking all intermediate direct
definitions against current main yields the same 11 empty matches. Short shared lines,
renaming, reorganized code and work outside these overlays limit this test. It cannot
establish that no prior code or research survives.

## Publication and license record

The repository creation time and the first license commit are 150 seconds apart.
GitHub records [the external repository](https://api.github.com/repos/loopyd/bof3-decompilation)
as `fork: false`. That field describes GitHub's fork network. It does not identify a source tree.

```mermaid
sequenceDiagram
    participant R as Correia
    participant L as loopyd
    participant P as Public repository
    R->>L: July 26, message about a public fork
    L->>R: July 31, reply on community participation
    L->>P: July 31, creation and GPL text
    L->>P: August 1, CC0 text then license removal
    L->>P: August 2, cleanup commit
    R->>P: August 2, removal request
    R->>P: August 3, deadline comment
    L->>P: August 3, close without merging
```

All rows below use 2026 UTC. Plus and minus signs count lines added to and removed from the named
files. The [license history](https://github.com/loopyd/bof3-decompilation/commits/880847454920c62fc80d34962663eb1aeec33052/LICENSE)
records three changes.

| UTC                  | Evidence                                                                                                                                                                      | Recorded change                                                                                                                                                                        |
| -------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| July 31 18:23:01     | [Repository metadata](https://api.github.com/repos/loopyd/bof3-decompilation)                                                                                                 | GitHub creates the repository record.                                                                                                                                                  |
| July 31 18:25:31     | [`3b9012534f`](https://github.com/loopyd/bof3-decompilation/commit/3b9012534f3cf98f37992cce92b94b4335b111af)                                                                  | `LICENSE` +674, GPL version 3. The subject specifies GPL-3.0-only. README +6 describes original project material and retains third-party licenses.                                     |
| July 31 18:29:37     | [`cb455bc894`](https://github.com/loopyd/bof3-decompilation/commit/cb455bc8941d3aa78d9a32bc1af8b4f177f7c60d)                                                                  | `CREDITS.md` +27 names Correia and the April 17 archive origin. README +9/-6.                                                                                                          |
| August 1 02:56:09    | [`b1adda632c`](https://github.com/loopyd/bof3-decompilation/commit/b1adda632cb45e4c7092e41eee3bd2ffc45ca149)                                                                  | Credits +2 for clean matches.                                                                                                                                                          |
| August 1 03:03:39    | [`464f92b51b`](https://github.com/loopyd/bof3-decompilation/commit/464f92b51b8e1bb9ad995977381bd119a863ff86)                                                                  | Credits +4 gives the first decompilation commit as July 23 at 07:48:56 UTC. The earlier configuration commit has a different purpose.                                                  |
| August 1 03:04:50    | [`72dd431ed9`](https://github.com/loopyd/bof3-decompilation/commit/72dd431ed941bff383666e9f5d91be18ec1891a4)                                                                  | Credits +3/-3 substitutes an October 26, 2025 repository creation date for that first-match date.                                                                                      |
| August 1 16:30:28    | [`52ae8ef66f`](https://github.com/loopyd/bof3-decompilation/commit/52ae8ef66f17a0116b0a8b46f60d842f3cb8e7ff)                                                                  | `LICENSE` +121/-674 changes to CC0 1.0. README +9/-5 and credits +2/-2.                                                                                                                |
| August 1 16:32:59    | [`552ef93465`](https://github.com/loopyd/bof3-decompilation/commit/552ef9346528f31d28fa526408804ab6efb96069)                                                                  | README removes the nine-line license section.                                                                                                                                          |
| August 1 16:38:59    | [`fcca1546c2`](https://github.com/loopyd/bof3-decompilation/commit/fcca1546c208b9da40151a2bca262a82822ae26a)                                                                  | Deletes all 121 lines of `LICENSE`. The [audited tree](https://github.com/loopyd/bof3-decompilation/tree/880847454920c62fc80d34962663eb1aeec33052) lacks that root file.               |
| August 2 02:41:01    | [`f067a9a41d`](https://github.com/loopyd/bof3-decompilation/commit/f067a9a41d8c52e90476737fc32c1715a2f1e435)                                                                  | GitHub reports 104 files, +493/-2,984. Local Git with rename detection reports +483/-2,974, six additions, 31 deletions, 64 edits and three renames into `docs/agents/`. README +2/-2. |
| August 2 17:44:19    | [PR 2](https://github.com/loopyd/bof3-decompilation/pull/2)                                                                                                                   | Correia requests removal of infrastructure and disputes consent to publication and licensing.                                                                                          |
| August 3 12:33:44    | [Comment](https://github.com/loopyd/bof3-decompilation/pull/2#issuecomment-5166352301)                                                                                        | Sets August 9 as a deadline and disputes the cleanup. Edited 14:55:20.                                                                                                                 |
| August 3 23:19:57    | [Closing response](https://github.com/loopyd/bof3-decompilation/pull/2#issuecomment-5172765292)                                                                               | The maintainer closes PR 2 without merging. Edited 23:24:23.                                                                                                                           |
| November 11 18:49:15 | [PR 3](https://github.com/loopyd/bof3-decompilation/pull/3), [`3007091132`](https://github.com/loopyd/bof3-decompilation/commit/3007091132249135791beb778eed11de1d0fa59f)     | Merges the audio retirement. Git records author time 18:43:29 and committer time 18:49:14.                                                                                             |
| December 25 19:14:57 | [PR 4095](https://github.com/raulcorreia7/bof3-decomp/pull/4095), [`fd65eb4e25`](https://github.com/raulcorreia7/bof3-decomp/commit/fd65eb4e2556b744448a0c9496e3ff30d03bd93c) | This project's README describes a clean restart and disputes authorization.                                                                                                            |
| December 26 01:09:18 | [`553297efd4`](https://github.com/loopyd/bof3-decompilation/commit/553297efd4083b0950b7704e8ccbf71a3cb56254)                                                                  | External README +17/-18.                                                                                                                                                               |
| December 26 01:39:03 | [`93fe4ee04b`](https://github.com/loopyd/bof3-decompilation/commit/93fe4ee04bd5e15107ac4468e764406a15ee5d94)                                                                  | External README +44/-44 introduces the October 2025 start statement.                                                                                                                   |
| December 26 01:40:06 | [`f5569976fc`](https://github.com/loopyd/bof3-decompilation/commit/f5569976fc72f779c16d37a78652cc74d825623f)                                                                  | External README +10/-10 retains that statement.                                                                                                                                        |

## What the public claims establish

The [request](https://github.com/loopyd/bof3-decompilation/pull/2) and [response](https://github.com/loopyd/bof3-decompilation/pull/2#issuecomment-5172765292)
give different accounts. The five attachment files agree by SHA-256 with the images linked
from the response. Screenshots record what was displayed. They cannot authenticate the
accounts, complete conversation or time zones.

| Claim or question                                                    | Evidence and limits                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              |
| -------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Did the conversation allow a public fork?                            | The [July 26 screenshot](https://github.com/user-attachments/assets/aaafd3b9-0639-4211-8b00-5b50632a17a1) displays `07/26/2026 11:38 AM` and “Fork it, make it open source. I will keep myself private”. It names neither a license nor a list of files. Correia later expressly disputes permission in PR 2.                                                                                                                                                                                                                                                    |
| Did the reply follow two days later?                                 | The [reply](https://github.com/user-attachments/assets/ed960bb8-27df-48ac-b96b-45cff2eb834a) shows `7/31/26, 11:19 AM`. The dates are five calendar days apart, or 4 days 23 hours 41 minutes on a common clock. The response mentions two days of deliberation. Its duration cannot be inferred from the timestamps.                                                                                                                                                                                                                                            |
| Which projects were forks?                                           | The [EMI extractor](https://github.com/user-attachments/assets/8bac7029-e33e-465f-b03d-4321bbef85e7), [disc utility](https://github.com/user-attachments/assets/8972250c-1bc6-450b-ad25-1a9270c10071) and [Ghidra helper](https://github.com/user-attachments/assets/2c748499-25c0-4ee8-ace3-3d70d0fec204) show `raulcorreia7` forks of `loopyd` projects. The August 7 archive records are later records. The screenshots do not establish the origin of all game code.                                                                                         |
| Which project started first?                                         | [Credits](https://github.com/loopyd/bof3-decompilation/blob/880847454920c62fc80d34962663eb1aeec33052/CREDITS.md) give `2025-10-26T20:24:04Z` for a separate, inaccessible repository. The `rebof3` creation record predates that claim, but its retained commits start in March. Neither date establishes the first research activity.                                                                                                                                                                                                                           |
| Did PR 2 affect only infrastructure?                                 | Its [files](https://github.com/loopyd/bof3-decompilation/pull/2/files) from [`f067a9a41d`](https://github.com/loopyd/bof3-decompilation/commit/f067a9a41d8c52e90476737fc32c1715a2f1e435) to [`ad4ab5f267`](https://github.com/loopyd/bof3-decompilation/commit/ad4ab5f267efa1c0562f98e8be220f042f55da07) show 167 removals and 113 modifications, +331/-118,821. This includes 43 audio removals and 34 paths under `src/` (+331/-248, seven deleted and 27 edited). The stated intent to preserve game work cannot substitute for a build of the proposed tree. |
| Did the earlier work consist only of the extractor?                  | The helper fork records, `rebof3` dev log and battle results establish wider involvement. The earliest dev entry labeled `loopyd` is `09df1c12c8` at `2026-03-25T08:58:39Z`. The `xbof3` and `emi-ex-v2` main logs list only Correia. Author fields alone cannot establish independent implementation.                                                                                                                                                                                                                                                           |
| Can the public root support the original README's blanket exclusion? | [The original wording](https://github.com/raulcorreia7/bof3-decomp/commit/fd65eb4e2556b744448a0c9496e3ff30d03bd93c) goes beyond the evidence. No shared commit IDs survive, but the archive and import share C files and the battle comparison finds earlier matching bodies.                                                                                                                                                                                                                                                                                    |
| Did either development approach prove faster?                        | The July 31 reply discusses community participation and automation. The [external README](https://github.com/loopyd/bof3-decompilation/blob/880847454920c62fc80d34962663eb1aeec33052/README.md) also describes agent workflows. Neither author fields nor different progress denominators measure the contribution of automation.                                                                                                                                                                                                                                |

### Audio attribution

The [closing response](https://github.com/loopyd/bof3-decompilation/pull/2#issuecomment-5172765292) alleges that
`psx-audio` used DuckStation CPU code. At [`483c157ea4`](https://github.com/loopyd/bof3-decompilation/commit/483c157ea44f18ad3e917752a56e17ecb32483c5) the [audio tree](https://github.com/loopyd/bof3-decompilation/tree/483c157ea44f18ad3e917752a56e17ecb32483c5/tools/c/psx-audio)
has 42 files. Its two case-insensitive DuckStation references are the
[README link](https://github.com/loopyd/bof3-decompilation/blob/483c157ea44f18ad3e917752a56e17ecb32483c5/tools/c/psx-audio/README.md#L121) and the
[table attribution](https://github.com/loopyd/bof3-decompilation/blob/483c157ea44f18ad3e917752a56e17ecb32483c5/tools/c/psx-audio/util.h#L79-L82).
The latter explicitly says the table was extracted. All 512 signed values of `PSX_GAUSS`
equal [DuckStation's SPU table](https://github.com/stenzek/duckstation/blob/42bf523e891fad7959a4d9dd171929a65ea25988/src/core/spu.cpp#L1939)
in order. This is audio interpolation data.

For the CPU allegation, the [741-line C file](https://github.com/loopyd/bof3-decompilation/blob/483c157ea44f18ad3e917752a56e17ecb32483c5/tools/c/psx-audio/psx_machine.c)
contains 24,442 bytes. The same normalization as the battle comparison yields 4,956 distinct
20-element windows. None occurs in the 24 files matching `src/core/cpu*.cpp` or
`src/core/cpu*.h` in the [pinned DuckStation tree](https://github.com/stenzek/duckstation/tree/42bf523e891fad7959a4d9dd171929a65ea25988/src/core).
This test cannot exclude rewrites, other revisions or shorter fragments.

[PR 3](https://github.com/loopyd/bof3-decompilation/pull/3/files) changes 204 files (+1,276/-104,562).
Its audio directory accounts for 42 removals and 103,596 deleted lines.
The merge follows the closing response by 100 calendar days, or 99 days 19 hours
29 minutes 18 seconds. The timing does not explain the reason for the removal.

## Match reports

The [December 6 commit](https://github.com/raulcorreia7/bof3-decomp/commit/094280077f8142b981c63fc81f52d33bb47a9350)
at `2026-12-06T21:25:44Z` records the final unmatched function and 428 matching images.
The public import on November 3 and completion on December 6 are separate milestones.

```mermaid
xychart-beta
    title "Reported functions by project"
    x-axis ["bof3-decomp", "bof3-decompilation"]
    y-axis "Functions" 0 --> 14000
    bar [12997, 10404]
    line [12997, 7832]
```

Bars show totals. The line shows matched or completed counts in the same order.

| Project and evidence                                                                                                                | Snapshot                                                                                                                                |      Matched or completed | Scope                                    |
| ----------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------- | ------------------------: | ---------------------------------------- |
| [bof3-decomp report](https://raulcorreia7.github.io/bof3-status/report.json)                                                        | [84fb8ab146](https://github.com/raulcorreia7/bof3-decomp/commit/84fb8ab146a31fa64b472fba8016aad5778d9a59), 2026-12-16                   | 12,997 / 12,997 (100.00%) | 428 images, 1,913 complete units         |
| [bof3-decompilation status](https://github.com/loopyd/bof3-decompilation/blob/ea9584abfdb3f8872a909cd14912568f598fe591/status.json) | [3f13cf2a9e](https://github.com/loopyd/bof3-decompilation/commit/3f13cf2a9e8abef147a75a8081b7494d8be8aae7), 2026-12-24T22:44:33.164720Z |   7,832 / 10,404 (75.28%) | 398 targets, 187 partial, 2,385 unlifted |

The live report's SHA-256 is `d86dab5957adb9194facc701dab4c6ad18248af7e817bbde9cecbcbcceb701cb`.
The [December 12 fixture](https://github.com/raulcorreia7/bof3-status/blob/2bd4db57f68da09eaba863c233ac7e49f0bb21d6/data/report.json)
counts 12,998 functions. The external report uses a different inventory and categories.
The percentages describe each project's own inventory. They cannot establish source
lineage or compare development speed.

## Rechecking the record

Use a complete clone with the relevant refs. For the archive rows, access to the named
repository is required. The commands below use the external project's audited tip.

```sh
tip=880847454920c62fc80d34962663eb1aeec33052
git rev-list --count "$tip"
git log --reverse --topo-order --format='%H %T %P %aI %cI %an %cn %s' "$tip"
TZ=UTC git log --date=format-local:%Y-%m --format='%ad %an' "$tip" | sort | uniq -c
git ls-tree -r 483c157ea4 | grep -c '^100'
git diff --shortstat f067a9a41d ad4ab5f267
git diff --shortstat -M f067a9a41d^ f067a9a41d
```

Fetch [PR 2's head](https://github.com/loopyd/bof3-decompilation/pull/2/commits) separately with
`git fetch origin refs/pull/2/head` if needed. The branch and tag union comes from
`git rev-list --branches --tags --count` in a bare clone. For this repository, count the
three recorded remote tips above to reproduce the census after branch deletion.
