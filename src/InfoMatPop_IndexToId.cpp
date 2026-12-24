#include "game/info_mat_pop_funcs.h"

extern "C" {
unsigned int InfoMatPop_IndexToId(unsigned int param_1)
{
    switch (param_1) {
    case 0:
        return 0x24;
    case 1:
        return 0x22;
    case 2:
        return 0x29;
    case 3:
        return 0x25;
    case 4:
        return 0x23;
    case 5:
        return 0x27;
    case 6:
        return 0xe;
    case 7:
        return 0x14;
    default:
        return 0xffffffff;
    }
}
}
