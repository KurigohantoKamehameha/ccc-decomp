#include "game/task_funcs.h"

struct E8 {
    int a;
    unsigned char b;
    char p[3];
};

struct O {
    char pad[0x20];
    E8 e[2];
};

unsigned char Task_IsEnabled(void *oArg)
{
    O *o = (O *)oArg;
    unsigned char r = 0;
    int i;
    for (i = 0; i < 2; i++)
        r = r || o->e[i].b;
    return r;
}
