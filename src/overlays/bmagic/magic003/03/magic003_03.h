#ifndef OVERLAY_BMAGIC_MAGIC003_03_H
#define OVERLAY_BMAGIC_MAGIC003_03_H

/* The bmagic/magic003/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The modes of the combo task: the READY and GO labels, the button prompts, the hit count, then the attack. */
typedef enum BMagicSuperComboMode {
    BMAGIC_SUPER_COMBO_MODE_INIT,
    BMAGIC_SUPER_COMBO_MODE_SHOW_READY,
    BMAGIC_SUPER_COMBO_MODE_SHOW_GO,
    BMAGIC_SUPER_COMBO_MODE_PICK_BUTTON,
    BMAGIC_SUPER_COMBO_MODE_READ_BUTTON,
    BMAGIC_SUPER_COMBO_MODE_WAIT_RESULT,
    BMAGIC_SUPER_COMBO_MODE_SHOW_HIT_COUNT,
    BMAGIC_SUPER_COMBO_MODE_START_ATTACK,
    BMAGIC_SUPER_COMBO_MODE_END_ATTACK,
    BMAGIC_SUPER_COMBO_MODE_END
} BMagicSuperComboMode;

/* The most prompts the combo gives. */
#define BMAGIC_SUPER_COMBO_HIT_MAX 32

extern StepHandlers5 g_BMagicSuperComboStrikeStepHandlers;

void BMagic_SuperComboStrikeUpdate(void);

void BMagic_SuperComboAfterimageUpdate(void);

void BMagic_SuperComboHitImageStart(void);

void BMagic_SuperComboHitImagePlay(void);

void BMagic_SuperComboStrikeSpawn(void);

void BMagic_SuperComboAfterimageSpawn(void);

/* The target column of g_BattleEffects: each store forms its own slot base. */
extern BattleEffectTargetColumn D_801EC3A4[];
extern StepHandlers4            g_BMagicSuperComboAfterimageStepHandlers;
extern u8                       g_BMagicSuperComboPressTimes[];
extern u8                       g_BMagicSuperComboButtonMasks[];
extern Callback                 g_BMagicSuperComboModeHandlers[];
extern u8                       D_801F0B04[];
void                            BMagic_SuperComboDrawButton(s32 button);

/* A palette fade colour per row: the signed red, green and blue steps. */
extern RGBS8 g_BMagicSuperComboAfterimageTints[];

/* The letter count of each label, which centres it, and its glyph codes, 0 at the end and 0xFF for a space. */
extern u8 g_BMagicSuperComboLabelLengths[];
extern u8 g_BMagicSuperComboLabels[][13];
extern u8 g_BMagicSuperComboButtonCluts[];

/* The boxes by index: the four label backdrops, then the button glyph's; each the corner and the size. */
extern RectU16 g_BMagicSuperComboBoxes[];

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F0B38[];
#define BMAGIC_EFFECT_SLOTS D_801F0B38
#define BMAGIC_EFFECT_COUNT 32

void BMagic_SuperComboHitImageSpawn(void);

void BMagic_SuperComboDrawLabel(s32 label_index);
void BMagic_SuperComboDrawHitCount(s32 hits);
void BMagic_SuperComboDrawBox(s32 box_index);

void BMagic_SuperComboEnd(void);
void BMagic_SuperComboEndAttack(void);
void BMagic_SuperComboInit(void);
void BMagic_SuperComboPickButton(void);
void BMagic_SuperComboReadButton(void);
void BMagic_SuperComboShowGo(void);
void BMagic_SuperComboShowHitCount(void);
void BMagic_SuperComboShowReady(void);
void BMagic_SuperComboStartAttack(void);
void BMagic_SuperComboWaitResult(void);

void BMagic_SuperComboStrikeEnd(void);
void BMagic_SuperComboStrikeHit(void);
void BMagic_SuperComboStrikeJump(void);
void BMagic_SuperComboStrikeReturn(void);
void BMagic_SuperComboStrikeStart(void);
void BMagic_SuperComboAfterimageEnd(void);
void BMagic_SuperComboAfterimageJump(void);
void BMagic_SuperComboAfterimageStart(void);
void BMagic_SuperComboAfterimageTurn(void);

#endif
