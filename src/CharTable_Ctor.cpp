#include "game/char_table_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int CharTable_vtable;

void *CharTable_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 8)) = &CharTable_vtable;
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
