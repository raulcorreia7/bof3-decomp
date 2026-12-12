#ifndef PSX_PSYQ_H
#define PSX_PSYQ_H

/* The PsyQ SDK headers (@source: wiki:data/programs#psyq-sdk) */

/*
 * Include PsyQ headers for type definitions only (SVECTOR, RECT, etc.).
 * PsyQ function declarations in these headers are tolerated; the
 * config/symbols/<image>.toml rows provide the original-binary addresses at link time.
 * This header includes no game header except types.h.
 */
#include "platform/types.h"
#include "platform/assert.h"
#include "psx/gpu_types.h"

/* clang-format off */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <kernel.h>
#include <libcd.h>
#include <libetc.h>
#include <libsnd.h>
#include <libspu.h>
/* clang-format on */

/* Match the SDK declarations even where 32-bit int and long are distinct
 * C types. The generated host SDK replaces the original long spellings. */
#ifdef PSX_HOST_LONG_H
typedef psx_long_t  PsyqLong;
typedef psx_ulong_t PsyqULong;
#else
typedef long          PsyqLong;
typedef unsigned long PsyqULong;
#endif

struct EXEC;

/* The PS1 sizes of the SDK records the game's tables hold. */
ASSERT_SIZE(SVECTOR, 8);
ASSERT_SIZE(RECT, 8);
ASSERT_PSX_SIZE(POLY_FT4, 40);
ASSERT_SIZE(CdlLOC, 4);
ASSERT_PSX_SIZE(SpuVoiceAttr, 64);

/* Declarations the retail release provided that its 3.7 headers omit. Every
 * name here has a retail address and a reader; nothing else belongs here. */

/* retail 0x8017B2B4 reads no argument and returns a zero-extended byte; 3.7 libgpu.h getTPage and setDrawTPage call it with none. */
/* GetGraphType (slus), GetGraphType (logo) */
/* func_8017B2B4 (slus), func_801D40F8 (logo) */
extern s32  GetGraphType(void);
/* retail 0x8017B438 reads a0 as a log string and a1 as RECT; 3.7 SYS.OBJ exports it and libgpu.h does not declare it. */
/* checkRECT (slus), checkRECT (logo) */
/* func_8017B438 (slus), func_801D427C (logo) */
extern void checkRECT(char* log, RECT* rect);

/* Game-only: SDK internals the game calls; no staged header declares them. */
/* func_80168F20 */
s32         _SpuInit(s32 hot); /* 0x80168F20 */
/* func_8016FC90 */
extern void SeAutoPan(s16 voice, s16 pan_from, s16 pan_to, s16 delta);
/* func_8016FE40 */
extern void SetAutoPan(s16 voice);
/* func_80170184 */
extern void SeAutoVol(s16 voice, s16 vol_from, s16 vol_to, s16 delta);
/* func_80170334 */
extern void SetAutoVol(s16 voice);
/* func_801729D0 */
void        _SsVmSetSeqVol(s16 seq, u16 vol_l, u16 vol_r, s32 mode); /* 0x801729D0 */
/* func_80173CB0 */
extern s16  SsVabOpenHeadWithMode(s32 header_address, s16 vab_id, s32 mode, s32 spu_address); /* 0x80173CB0 */
void        __main(void);
/* func_8017F1FC (slus), func_801D7B84 (logo) */
s32         SetPatchPad(void);
/* func_8017F27C (slus), func_801D7C04 (logo) */
extern s32  RemovePatchPad(void);
/* func_8017F2B4 (slus), func_801D7C3C (logo) */
s32         _Pad1(void);
/* func_8017F31C (slus), func_801D7CA4 (logo) */
s32         _IsVSync(void);
/* func_8017F35C (slus), func_801D7CE4 (logo) */
s32         InitPAD2(s32 buffer_a, s32 size_a, s32 buffer_b, s32 size_b); /* 0x801D7CE4 */
/* func_8017F36C (slus), func_801D7CF4 (logo) */
void        StartPAD2(void); /* 0x801D7CF4 */
/* func_8017F38C (slus), func_801D7D14 (logo) */
s32         PAD_init2(s32 type, s32 button_dest, s32 pad_a, s32 pad_b); /* 0x801D7D14 */
/* func_8017F39C (slus), func_801D7D24 (logo) */
s32         SysEnqIntRP(s32 priority, s32* entry); /* 0x801D7D24 */
/* func_8017F3AC (slus), func_801D7D34 (logo) */
s32         SysDeqIntRP(s32 priority, s32* entry); /* 0x801D7D34 */
/* func_8017F3E4 (slus), func_801D7D6C (logo) */
s32         _patch_pad(void); /* 0x801D7D6C */

/* RotTrans into a matrix translation: PsyQ takes a VECTOR, MATRIX.t is long t[3]. */
#define RotTransMatrix(pos, matrix, flag) RotTrans(pos, (VECTOR*)(matrix).t, flag)

/* The packed x,y pair of vertex n of a primitive, as RotTransPers writes it. */
#define POLY_XY(prim, n)                  ((DVECTOR*)&(prim)->x##n)

#endif
