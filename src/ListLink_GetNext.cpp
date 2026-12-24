#include "game/list_link_funcs.h"

struct S {
    char pad[0x4];
    int v;
};

int ListLink_GetNext(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
