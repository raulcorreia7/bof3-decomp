#ifndef OVERLAY_PARTY_ITEM_H
#define OVERLAY_PARTY_ITEM_H

#include "types.h"
#include "game/item.h"

bool Item_PassesTest(u8 test, u8 character_id, u8 category, u8 item_id);
bool Item_Add(s32 category, u8 item_id, u8 count, s32 unused);
u8*  Item_GetRecord(s32 category, s32 item);
s32  Item_GetIcon(ItemCategory category, s32 item_id);
u8   Item_GetEquipability(u8 category, u8 item);
u32  Item_GetFlags(u32 category, u32 item);
bool Item_VitalHas(s32 item_id);
s32  Item_VitalAdd(u8 item_id);
s32  Item_Count(u8 category, u8 item_id, u8 mode);
u8   Item_CountHeld(u32 category);
u8   Item_Remove(s32 category, u8 item_id, s32 count, s32 unused);
s32  Item_GetDescription(s32 category, s32 item_id);

bool Item_CanEquip(s32 bit, s32 role, ItemCategory category, s32 item_id);
s32  Item_VitalRemove(s32 item_id);

#endif
