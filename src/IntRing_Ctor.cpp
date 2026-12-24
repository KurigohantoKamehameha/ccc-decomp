#include "game/int_ring_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int IntRing_vtable;

void *IntRing_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 0xC)) = &IntRing_vtable;
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    (*(int *)((char *)arg0 + 8)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
