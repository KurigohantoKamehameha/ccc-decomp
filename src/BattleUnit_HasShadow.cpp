#include "game/battle_unit_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BattleUnit_HasShadow(int arg0, int arg1)
{
    if ((arg0 != 0x1F) || (arg1 == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
