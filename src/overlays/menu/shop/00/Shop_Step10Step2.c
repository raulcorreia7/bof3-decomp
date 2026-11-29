#include "shop_00.h"

/* func_801D65A0 */
MATCH void Shop_Step10Step2(void) {
    u8 count;

    func_801D6E94();
    SND_XAStartStream(0, 1);
    count      = D_80148651;
    D_80148654 = 0x96;
    D_80148651 = count + 1;
}
