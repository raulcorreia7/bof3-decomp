#ifndef OVERLAY_BMAGIC_MAGIC064_03_H
#define OVERLAY_BMAGIC_MAGIC064_03_H

/* The bmagic/magic064/03 overlay. Only this image includes the file. */

#include "area/area.h"
#include "overlays/bmagic/bmagic.h"

/* The twelve step callbacks at D_801EEC10, copied to the stack and indexed by the work state byte. */

extern const StepHandlers12 D_801EEC10;

/* The battle work image a party member's record begins with. */
static inline BattleWorkImage* BMagic_MemberImage(PartyMember* member) {
    return (BattleWorkImage*)member;
}

/* D_801EEC40 */
extern const StepHandlers4 g_BMagicWeretigerChildStepHandlers;
/* D_801EEC50 */
extern const StepHandlers3 g_BMagicWeretigerCopyStepHandlers;
/* The five step handlers of BMagic_WeretigerBurstUpdate, copied to the stack and run by header.step. */
extern const StepHandlers5 D_801EEC5C;
/* D_801EEC70 */
extern const StepHandlers3 g_BMagicWeretigerImageStepHandlers;

/* The screen offset of the ring centre from a battler, by facing. */
extern s8 D_801F138C[][2];

/* One sprite cell's texture coordinates: u and v of the cell in the effect's texture page. */
extern Vec2U16 D_801F13A4[];

/* The record D_801F28B4 points at: a ring of line segments that spreads from its centre. */
typedef struct Magic064Ring {
    u8    active;      /* +0x00 nonzero while the ring is live */
    u8    mode;        /* +0x01 the handler BMagic_WeretigerStreakUpdate runs */
    s16   angle;       /* +0x02 the angle of the first segment */
    s32   x;           /* +0x04 the centre */
    s32   y;           /* +0x08 */
    Coord inner;       /* +0x0C the inner radius, 16.16 */
    Coord outer;       /* +0x10 the outer radius, 16.16 */
    s32   inner_speed; /* +0x14 added to the inner radius each frame */
    s32   outer_speed; /* +0x18 added to the outer radius each frame */
} Magic064Ring;

ASSERT_OFFSET(Magic064Ring, mode, 0x01);
ASSERT_OFFSET(Magic064Ring, angle, 0x02);
ASSERT_OFFSET(Magic064Ring, x, 0x04);
ASSERT_OFFSET(Magic064Ring, y, 0x08);
ASSERT_OFFSET(Magic064Ring, inner, 0x0C);
ASSERT_OFFSET(Magic064Ring, outer, 0x10);
ASSERT_OFFSET(Magic064Ring, inner_speed, 0x14);
ASSERT_OFFSET(Magic064Ring, outer_speed, 0x18);
ASSERT_SIZE(Magic064Ring, 0x1C);

/* The 0xC0 rings; BMagic_WeretigerBurstUpdate runs each live one through D_801F28B4. */
#define MAGIC064_RING_COUNT 0xC0

extern u16 D_80149336;
/* D_8014933D */
extern u8  g_AreaCellPacketCount;

extern Magic064Ring  D_801F13B4[MAGIC064_RING_COUNT];
extern Magic064Ring* D_801F28B4;

void BMagic_DoNothing(void);
void BMagic_DoNothing_801EF29C(void);
void BMagic_WeretigerBurst(void);
void BMagic_WeretigerCopyAlloc(void);
void BMagic_WeretigerFadeIn(void);
void BMagic_WeretigerFocusActor(void);
void BMagic_WeretigerFreeFadeTarget(void);
void BMagic_WeretigerLoadForm(void);
void BMagic_WeretigerPose(void);
void BMagic_WeretigerReturn(void);
void BMagic_WeretigerWaitPose(void);
void BMagic_WeretigerWaitScript(void);
void BMagic_DispatchEffectStep(void);
void BMagic_WeretigerBurstUpdate(void);
void BMagic_WeretigerCopyUpdate(void);
void BMagic_WeretigerImageUpdate(void);
void BMagic_WeretigerBurstEnd(void);
void BMagic_WeretigerBurstGrow(void);
void BMagic_WeretigerBurstSpawn(void);
void BMagic_WeretigerBurstStart(void);
void BMagic_WeretigerBurstWaitOwner(void);
void BMagic_WeretigerCopyDispatch(void);
void BMagic_WeretigerNextStep(void);
void Effect_End(void);
void BMagic_WeretigerImageEnd(void);
void BMagic_WeretigerImageNext(void);
void BMagic_WeretigerImagePlay(void);
void BMagic_WeretigerDimDown(void);
void BMagic_WeretigerDimUp(void);
void BMagic_WeretigerDimWaitOwner(void);
void Effect_ClearTimerNextStep(void);

#endif
