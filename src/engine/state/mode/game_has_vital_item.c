#include "engine/slus/slus.h"

/* Forwards the byte at **cursor to Item_VitalHas and returns its low 8 bits. */
/* func_8015B798 */
MATCH u8 Game_HasVitalItem(u8** cursor) {
    return Item_VitalHas(**cursor) & BYTE_MASK;
}
