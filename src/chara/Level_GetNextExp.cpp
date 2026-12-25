#include "game/level_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Level_GetNextExp(int arg0)
{
    if (arg0 < 0x63) {
        return arg0 * arg0 * 0xA;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
