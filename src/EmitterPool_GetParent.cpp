#include "game/emitter_pool_funcs.h"

extern "C" {
typedef int code(...);

int EmitterPool_GetParent(short param_1)
{
    int iVar1;

    iVar1 = EmitterPool_Get((int)param_1);
    if (iVar1 == 0) {
        return 0;
    }
    iVar1 = EmitterPool_Get((int)*(short *)(iVar1 + 0xda));
    return iVar1;
}
}
