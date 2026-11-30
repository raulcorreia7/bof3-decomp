#include "shop_00.h"

/* Cells of 6 bytes, two cells per 0xC row: Menu_PartySwapDrawRows reads [a * 6 + b * 0xC]. needs: type, the cell members. */
u8 D_801E5BC8[0x24] = {
    0x11, 0x00, 0x3E, 0x00, 0x00, 0x00, 0x9D, 0x00, 0x41, 0x00, 0x01, 0x00, 0x11, 0x00, 0x74, 0x00, 0x00, 0x00,
    0x9D, 0x00, 0x75, 0x00, 0x01, 0x00, 0x11, 0x00, 0xAA, 0x00, 0x00, 0x00, 0x9D, 0x00, 0xA9, 0x00, 0x01, 0x00,
};

Callback g_PartySwapStepHandlers[PARTY_SWAP_STEP_COUNT] = {Menu_RunPartySwapOpen, Menu_PartySwapSlideIn, Menu_PickPartyMember, Menu_RunPartySwapReplace};

Callback g_PartySwapOpenStepHandlers[PARTY_SWAP_SUB0_COUNT] = {Menu_PartySwapOpenInit, Menu_StartFadeIn, Menu_PartySwapOpenWait};

Callback g_PartySwapReplaceStepHandlers[PARTY_SWAP_SUB3_COUNT] = {Menu_PartySwapReplaceOpen, Menu_PartySwapReplaceWait, Menu_PartySwapReplaceChoose, Menu_PartySwapReplaceEnd};

/* Where the party stands on the boat after the Black Ship, one position per party slot; read by Menu_PartySwapReplaceChoose. */
BoatPartyPos g_ShopBoatPartyPositions[PARTY_SLOT_COUNT] = {
    {0x00328000, 0x002C0000, 0x01800000, 0},
    {0x00348000, 0x002B0000, 0x01800000, 0},
    {0x00348000, 0x002D0000, 0x01800000, 0},
};

/* The step each facing walks, by Facing; read by Menu_PartySwapReplaceChoose. */
Pos2 g_ShopFacingSteps[8] = {
    {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}, {1, 0},
};

u8 D_801E5C68[8] = {0xFF, 0xFF, 0xA0, 0x62, 0x00, 0x00, 0x00, 0x00};

u8 D_801E5C70[8] = {0x64, 0x88, 0x81, 0x88, 0x00, 0x30, 0x31, 0x0B};

u8 D_801E5C78[12] = {0x00, 0x00, 0x0B, 0x01, 0x00, 0x14, 0x02, 0x00, 0x0C, 0x00, 0x00, 0xFF};

u8 D_801E5C84[12] = {0x0F, 0x00, 0x09, 0x11, 0x00, 0x0A, 0x12, 0x00, 0x15, 0x00, 0x00, 0xFF};

u8 D_801E5C90[24] = {
    0x00, 0x00, 0x0B, 0x01, 0x00, 0x2D, 0x02, 0x00, 0x0C, 0x00, 0x00, 0xFF, 0x0F, 0x00, 0x09, 0x11, 0x00, 0x0A, 0x12, 0x00, 0x2E, 0x00, 0x00, 0xFF,
};

u8 D_801E5CA8[12] = {0x0F, 0x00, 0x09, 0x11, 0x00, 0x0A, 0x12, 0x00, 0x1F, 0x00, 0x00, 0xFF};

u8 D_801E5CB4[12] = {0x0F, 0x00, 0x09, 0x11, 0x00, 0x0A, 0x12, 0x00, 0x2F, 0x00, 0x00, 0xFF};

u8 D_801E5CC0[12] = {0x00, 0x00, 0x28, 0x00, 0x01, 0x2B, 0x00, 0x02, 0x2D, 0x00, 0x00, 0xFF};

u8 D_801E5CCC[12] = {0x01, 0x00, 0x29, 0x01, 0x02, 0x2E, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00};

u8 D_801E5CD8[16] = {0x0A, 0x00, 0x2A, 0x0A, 0x01, 0x2C, 0x0A, 0x02, 0x2F, 0x00, 0x00, 0xFF, 0x12, 0x11, 0x07, 0x00};

Callback g_SkillInkStepHandlers[SKILL_INK_STEP_COUNT] = {Menu_SkillInkOpen, Menu_SkillInkChooseCommand, Menu_RunSkillInkSub2, Menu_RunSkillInkSub3, Menu_SkillInkWaitClose};

Callback g_SkillInkSub2StepHandlers[SKILL_INK_SUB2_COUNT] = {Menu_SkillInkSub2Step0, Menu_SkillInkSub2Step1, Menu_SkillInkSub2Step2, Menu_SkillInkSub2Step3, Menu_SkillInkSub2Step4};

Callback g_SkillInkSub3StepHandlers[SKILL_INK_SUB3_COUNT] = {Menu_SkillInkSub3Step0, Menu_SkillInkSub3Step1, Menu_SkillInkSub3Step2};

u8 D_801E5D1C[8] = "NOTE";
u8 D_801E5D24[8] = "SKILL";

Callback g_AbilityStockCommands[3] = {Menu_PackAbilityStock, Menu_SortAbilityStockByCostDescending, Menu_SortAbilityStockByCostAscending};

u8 D_801E5D38[] = "Ink";

Callback g_ShopStep9StepHandlers[SHOP_STEP9_COUNT] = {Shop_RunStep9Sub0, Shop_RunStep9Sub1, Shop_RunStep9Sub2};

Callback g_ShopStep9Sub0StepHandlers[SHOP_STEP9_SUB0_COUNT] = {Shop_Step9Sub0Step0, Shop_Step9Sub0Step1};

Callback g_ShopStep9Sub1StepHandlers[SHOP_STEP9_SUB1_COUNT] = {Shop_Step9Sub1Step0, Shop_Step9Sub1Step1, Shop_Step9Sub1Step2};

Callback g_ShopStep9Sub2StepHandlers[SHOP_STEP9_SUB2_COUNT] = {Shop_Step9Sub2Step0, Shop_Step9Sub2Step1, Shop_Step9Sub2Step2};
