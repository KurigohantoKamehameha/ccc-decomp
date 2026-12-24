#include "game/int_ring_funcs.h"
#include "game/int_ring_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *IntRing_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 0xC)) = (int *)&IntRing_vtable;
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    (*(int *)((char *)arg0 + 8)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
