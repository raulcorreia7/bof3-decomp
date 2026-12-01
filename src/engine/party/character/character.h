#ifndef OVERLAY_PARTY_CHARACTER_H
#define OVERLAY_PARTY_CHARACTER_H

#include "types.h"
#include "game/character.h"

void Char_ApplyLevelUps(s32 char_id);
void Char_RebuildPartyStats(void);
void Char_RebuildStats(Character* record);
void Char_PreviewEquip(u8 character_id, u8 slot, u8 item_id, u8* flags, u16* values);
s32  Char_AbilityAdd(s32 ability_id, s32 character_index, s32 to_stock, s32 mode);
bool Char_HPRestore(s32 character_index, s32 amount, s32 use_battle_copy);
s32  Char_APRestore(s32 character_index, s32 amount, s32 use_battle_copy);
s32  Char_AddCappedStat(u16* value, s32 delta);
s32  Char_AddWillpower(u8* value, u16 delta);
s16  Char_AddStat(u16* value, s16 delta);
s16  Char_AddPoints(u16* value, u16 limit, s16 delta);
u32  Char_AddPercent(u8* value, u8 delta);
u32  Char_ClearStatus(u8 index, u16 mask, u8 mode);
s32  Char_AbilityGetElement(s32 ability_id);
u8   Char_AbilityGetCost(u8 character_index, u8 ability_type, u8 mode);
u8*  Char_GetAbilities(u8 character_index, u8 ability_id, u8 mode);
void Char_HPAdd(s32 amount, u8 char_id);
u16  Char_HPLose(s32 amount, s32 character_id);
s32  Char_APSpend(s32 requested, s32 character_id);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_PARTY_CHARACTER_H_LOCAL)
#define OVERLAY_PARTY_CHARACTER_H_LOCAL

void Char_ApplyMaster(Character* character);
/* Retail calls this executable makes into its own units and the overlays. */
void Char_ApplyWeapon(Character* character);
void Char_ApplyArmor(Character* character);
void Char_ApplyAccessories(Character* character);
s32  Char_AddResistance(u8* counter, s32 delta);
s32  Char_CountEquipped(s32 character_index, s32 equip_group, s32 item_id);

#endif
