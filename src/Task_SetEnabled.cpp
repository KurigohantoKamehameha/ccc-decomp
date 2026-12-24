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

void Task_SetEnabled(Bpt *bpt, unsigned char v)
{
    O *o = (O *)bpt;
    int i;
    for (i = 0; i < 2; i++)
        o->e[i].b = v;
}
