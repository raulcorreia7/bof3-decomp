#include "shop_00.h"

/* func_801E2084 */
MATCH void Shop_Step9Sub0Step0(void) {
    u8 count;

    func_801E2650();
    count      = D_80148652;
    D_80148654 = 6;
    D_80148652 = count + 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
}
