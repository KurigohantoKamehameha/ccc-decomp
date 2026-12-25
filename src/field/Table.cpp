#include "game/mem_funcs.h"
#include "game/table_funcs.h"

struct Arr {
    int a, b, c;
    unsigned short stride;
    unsigned short x;
    char data[1];
};

char *Table_GetRow(void *pArg, int i)
{
    Arr *p = (Arr *)pArg;
    char *base = p->data;
    return base + p->stride * i;
}

unsigned int Table_NewRowOrFail(int *param_1, unsigned int param_2, int param_3)
{
    int new_var;
    void *pvVar1;
    if ((((*param_1) == 0) || (((unsigned int)param_1[1]) <= param_2)) ||
        ((pvVar1 = Mem_NewArray(param_3 << 2), pvVar1 == (void *)0x0))) {
        return 0;
    }
    *((void **)((*param_1) + (param_2 * 8))) = pvVar1;
    new_var = param_2 * 8;
    *((int *)(((*param_1) + new_var) + 4)) = param_3;
    return 1;
}
