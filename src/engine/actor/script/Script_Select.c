#include "engine/slus/slus.h"

/* Forwards the script_index byte to Script_Begin with a zero extra operand. */
MATCH void Script_Select(u8 script_index) {
    Script_Begin(script_index, 0);
}
