#include "game/int_ring_funcs.h"
#include "game/mem_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void IntRing_Clear(void *arg0)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)arg0 + 0));
    if (temp_a0 != 0) {
        Mem_FreeHeap3((void *)temp_a0);
        (*(int *)((char *)arg0 + 0)) = 0;
    }
    (*(int *)((char *)arg0 + 4)) = 0;
}

#ifdef __cplusplus
}
#endif
