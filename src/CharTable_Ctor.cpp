#include "game/char_table_funcs.h"
#include "game/char_table_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CharTable_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 8)) = (int *)&CharTable_vtable;
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
