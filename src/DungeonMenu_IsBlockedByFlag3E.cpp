#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_10003;

int DungeonMenu_IsBlockedByFlag3E(int arg0, int arg1)
{
    if ((((arg0 << 0x10) | arg1) == &D_10003) && (Flag_Get(0x3E) != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
