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
