#include "game/emitter_pool_funcs.h"
#include "game/slot_funcs.h"
#include "game/vfpu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Slot_ClearNoFail_08955060(void *arg0)
{
    int var_s2;
    void *var_s1;

    (*(int *)((char *)arg0 + 0)) = 0;
    (*(short *)((char *)arg0 + 4)) = 0;
    (*(short *)((char *)arg0 + 6)) = 0;
    (*(short *)((char *)arg0 + 0x48)) = -1;
    (*(signed char *)((char *)arg0 + 0x4A)) = 0;
    (*(signed char *)((char *)arg0 + 0x4B)) = 0;
    var_s2 = 0;
    var_s1 = arg0;
    do {
        EmitterPool_Free((*(short *)((char *)var_s1 + 8)));
        var_s2 += 1;
        var_s1 = (void *)((signed char *)var_s1 + 2);
    } while (var_s2 < 0x20);
    sceVfpuMemset((unsigned char *)(void *)((signed char *)arg0 + 8), -1, 0x40);
}

#ifdef __cplusplus
}
#endif
