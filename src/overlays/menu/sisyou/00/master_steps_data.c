#include "sisyou_00.h"

/* The overlay's data block, in retail address order. */

/* Panel sprite frames handed to UI_SpriteDrawRun. */
u8 D_801D3F58[MASTER_MENU_SPRITE_BANK_SIZE] = {
    0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x03, 0x00, 0x01, 0x03, 0x02, 0x03, 0x03, 0x05, 0x04, 0x04, 0x00, 0x01, 0x04, 0x02, 0x03, 0x04, 0x05, 0x04, 0x05, 0x00, 0x01, 0x05, 0x02,
    0x03, 0x05, 0x05, 0x04, 0x06, 0x00, 0x01, 0x06, 0x02, 0x03, 0x06, 0x05, 0x04, 0x07, 0x00, 0x01, 0x07, 0x02, 0x03, 0x07, 0x05, 0x04, 0x08, 0x00, 0x01, 0x08, 0x02, 0x03, 0x08,
    0x05, 0x04, 0x09, 0x00, 0x01, 0x09, 0x02, 0x05, 0x09, 0x03, 0x06, 0x09, 0x04, 0x06, 0x09, 0x05, 0x07, 0x0A, 0x00, 0x08, 0x0B, 0x00, 0x09, 0x0B, 0x01, 0x0A, 0x0B, 0x02, 0x0A,
    0x0B, 0x03, 0x0A, 0x0B, 0x04, 0x0A, 0x0B, 0x05, 0x0B, 0x0B, 0x06, 0x0C, 0x0C, 0x00, 0x0D, 0x0C, 0x05, 0x0E, 0x0D, 0x00, 0x0D, 0x0D, 0x05, 0x0E, 0x0E, 0x00, 0x0D, 0x0E, 0x05,
    0x0E, 0x0F, 0x00, 0x12, 0x0F, 0x01, 0x10, 0x0F, 0x02, 0x10, 0x0F, 0x03, 0x10, 0x0F, 0x04, 0x10, 0x0F, 0x05, 0x13, 0x10, 0x00, 0x31, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
};

u8 D_801D3FE8[MASTER_MENU_SPRITE_090_SIZE] = {
    0x00, 0x00, 0x0F, 0x00, 0x01, 0x10, 0x00, 0x02, 0x10, 0x00, 0x03, 0x10, 0x00, 0x04, 0x10, 0x00, 0x05, 0x11, 0x01, 0x00, 0x09, 0x01,
    0x01, 0x0A, 0x01, 0x02, 0x0A, 0x01, 0x03, 0x0A, 0x01, 0x04, 0x0A, 0x01, 0x05, 0x0B, 0x01, 0x06, 0x0C, 0x00, 0x00, 0xFF, 0x00, 0x00,
};

u8 D_801D4014[MASTER_MENU_SPRITE_0BC_SIZE] = {
    0x02, 0x00, 0x0D, 0x02, 0x05, 0x0E, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
};

u8 D_801D4020[MASTER_MENU_SPRITE_0C8_SIZE] = {
    0x12, 0x00, 0x12, 0x12, 0x01, 0x10, 0x12, 0x02, 0x10, 0x12, 0x03, 0x10, 0x12, 0x04, 0x10, 0x12, 0x05, 0x13, 0x13, 0x00, 0x31, 0x00, 0x00, 0xFF,
};

/* Panel stat labels. */
u8   g_MenuLabelPower[MASTER_MENU_LABEL_SIZE]          = "Pwr";
u8   g_MenuLabelDefense[MASTER_MENU_LABEL_SIZE]        = "Def";
u8   g_MenuLabelIntelligence[MASTER_MENU_LABEL_SIZE]   = "Int";
u8   g_MenuLabelAgility[MASTER_MENU_LABEL_SIZE]        = "Agl";
char g_MenuLabelPoison[MASTER_MENU_LABEL_LONG_SIZE]    = "Pois";
char g_MenuLabelConfusion[MASTER_MENU_LABEL_LONG_SIZE] = "Conf";

/* Panel atlas records. */
/* clang-format off */
MenuPortraitSprite g_MenuPortraitAtlas[MASTER_MENU_ATLAS_COUNT] = {
    {120, 0, 176, 2},
    {40, 48, 240, 2},
    {80, 0, 32, 2},
    {160, 0, 192, 2},
    {200, 0, 208, 2},
    {40, 0, 0, 2},
    {80, 48, 208, 1},
    {0, 0, 16, 2},
    {120, 48, 224, 1},
    {120, 0, 176, 2},
    {0, 48, 224, 2},
    {160, 48, 240, 1},
};
/* clang-format on */

/* Master skill grants: {level threshold, ability id}; MASTER_SKILL_NONE marks an empty slot. */
MasterSkill g_MenuMasterSkills[MASTER_COUNT][MASTER_SKILL_COUNT] = {
    /* MASTER_BUNYAN */ {{2, ABILITY_RISKY_BLOW}, {5, ABILITY_FOCUS}, {8, ABILITY_SUPER_COMBO}, {10, ABILITY_DISEMBOWEL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_MYGAS */ {{1, ABILITY_FROST_SKILL}, {4, ABILITY_MEDITATION}, {6, ABILITY_MAGIC_BALL}, {8, ABILITY_TYPHOON_SKILL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_YGGDRASIL */ {{2, ABILITY_SANCTUARY}, {5, ABILITY_RECALL}, {8, ABILITY_SHIELD_SKILL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_DLONZO */ {{2, ABILITY_MONOPOLIZE}, {3, ABILITY_INTIMIDATE}, {4, ABILITY_STEAL}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_FAHL */ {{2, ABILITY_CHARGE}, {4, ABILITY_COUNTER}, {6, ABILITY_RESIST}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_DURANDAL */ {{1, ABILITY_UNMOTIVATE}, {2, ABILITY_FEIGN_SWING}, {3, ABILITY_BACKHAND}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_GIOTTO */ {{2, ABILITY_TRUMP}, {5, ABILITY_BERSERK}, {8, ABILITY_SUDDENDEATH}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_HONDARA */ {{2, ABILITY_PURIFY_SKILL}, {5, ABILITY_KYRIE_SKILL}, {8, ABILITY_BENEDICTION}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_EMITAI */ {{2, ABILITY_BARRIER_SKILL}, {4, ABILITY_MIND_SWORD}, {6, ABILITY_ENLIGHTEN}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_DEIS */ {{2, ABILITY_INFERNO_SKILL}, {5, ABILITY_BLIZZARD_SKILL}, {8, ABILITY_MYOLLNIR_SKILL}, {11, ABILITY_SIROCCO_SKILL}, {15, ABILITY_CELERITY}, MASTER_SKILL_NONE},
    /* MASTER_HACHIO */ {{2, ABILITY_MIGHTY_CHOP}, {4, ABILITY_DEMONBANE}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_BAIS */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_LANG */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_LEE */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_WYNN */ {{5, ABILITY_RISKY_BLOW}, {8, ABILITY_FOCUS}, {12, ABILITY_SUPER_COMBO}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_LADON */ {{3, ABILITY_MIND_S_EYE}, {5, ABILITY_HOLY_STRIKE}, {7, ABILITY_WARDOFLIGHT}, {9, ABILITY_AURA}, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
    /* MASTER_MERYLEEP */ {{2, ABILITY_CHARM}, {5, ABILITY_SHADOWWALK}, {8, ABILITY_WAR_SHOUT}, MASTER_SKILL_NONE, MASTER_SKILL_NONE, MASTER_SKILL_NONE},
};

/* Master stat bonuses: hp, ap, power, defense, agility, intelligence. */
/* clang-format off */
MasterStats g_MenuMasterStats[MASTER_COUNT] = {
    /* MASTER_BUNYAN */ {2, -2, 2, 1, 0, -3},
    /* MASTER_MYGAS */ {0, 1, -1, -1, 0, 2},
    /* MASTER_YGGDRASIL */ {-1, 1, -2, 1, 0, 2},
    /* MASTER_DLONZO */ {-1, -2, 1, 0, 1, 0},
    /* MASTER_FAHL */ {4, 0, 1, 3, -3, -3},
    /* MASTER_DURANDAL */ {0, 0, 0, 0, 0, 0},
    /* MASTER_GIOTTO */ {4, 3, -1, -1, -1, -1},
    /* MASTER_HONDARA */ {0, 1, -2, 0, 0, 1},
    /* MASTER_EMITAI */ {0, 4, -2, -2, 0, 4},
    /* MASTER_DEIS */ {-3, 3, 1, -3, 1, 3},
    /* MASTER_HACHIO */ {2, -2, 2, 1, -1, -1},
    /* MASTER_BAIS */ {0, 0, 1, 0, 0, 0},
    /* MASTER_LANG */ {0, 0, 0, 1, 0, 0},
    /* MASTER_LEE */ {0, 0, 0, 0, 0, 1},
    /* MASTER_WYNN */ {1, 0, 0, 0, 0, 0},
    /* MASTER_LADON */ {-6, -6, 2, 2, 1, 2},
    /* MASTER_MERYLEEP */ {-1, 0, -1, -1, 2, 0},
};
/* clang-format on */

u8 D_801D41BA = 0x00;
u8 D_801D41BB = 0x00;

/* Message ids the panels queue. */
s16 g_MenuMasterMessageIds[MASTER_MENU_MESSAGE_ID_COUNT] = {
    64, 0, 32, 128, 128, 0, 0, 144, 0, 43, 96, 92, 112, 132, 152, 80, 3, 0,
};

/* Step and sub-step handlers. */
Callback g_MasterMenuStepRoutines[MASTER_MENU_STEP_COUNT] = {
    Master_Start, Master_RunGreeting, Master_RunOffer, Master_RunEnroll, Master_RunQuit, Master_RunLesson, Menu_ApplyMasterMode,
};

Callback g_MasterGreetingStepRoutines[MASTER_MENU_SUBSTEP_COUNT] = {
    Master_GreetingStart,
    Master_GreetingEnd,
};

Callback g_MasterOfferStepRoutines[SISYOU_SUB2_HANDLER_COUNT] = {
    Master_StartOffer, Master_WaitOfferReply, Master_CheckAllEnrolled, Master_WaitAllEnrolledReply, Master_CheckPupils, Master_StartFarewell,
};

Callback g_MasterEnrollStepRoutines[SISYOU_SUB3_HANDLER_COUNT] = {
    Master_PartyListOpen, Master_PartyListSlideIn, Master_PickApprentice, Master_ConfirmEnroll, func_801D12FC, Master_Enroll, Master_WaitEnrollReply, Master_NextEnroll, Master_WaitEnrollMessage,
};

Callback g_MasterQuitStepRoutines[SISYOU_SUB4_HANDLER_COUNT] = {
    Master_PartyListOpen, Master_PartyListSlideIn, Master_PickQuitter, Master_ConfirmQuit, func_801D12FC, Master_Quit, Master_WaitQuitReply, Master_NextQuit, Master_WaitQuitMessage,
};

Callback g_MasterLessonStepRoutines[SISYOU_SUB5_HANDLER_COUNT] = {
    Master_LessonStart,
    Master_LessonGrant,
    Master_LessonNext,
};

u8 g_MenuMasterActorModes[MASTER_ACTOR_MODE_COUNT] = {
    GAME_NONE, GAME_NONE, GAME_NONE, 3, GAME_NONE, 3, GAME_NONE, GAME_NONE, GAME_NONE, 6, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, 0, 0, 0,
};

/* Shop panel state. */
u8 g_MenuMasterBannerLock = 0;
u8 g_MenuMasterStep       = 0;
u8 g_MenuMasterSubStep    = 0;
u8 g_MenuMasterPanelLock  = 0;

u8 D_801D4288               = 0;
u8 g_MenuMasterScrollOffset = 0;
u8 g_MenuMasterCursor       = 0;
