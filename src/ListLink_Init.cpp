#include "game/list_link_funcs.h"

struct S1;

struct S1 {
    char pad0[0x8];
    int data;
};

void *ListLink_Init(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    ListLink_Ctor((ListLink *)p0Arg);
    p0->data = 0;
    return p0;
}
