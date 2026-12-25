#include "game/task_funcs.h"

struct E8 {
    int a;
    unsigned char b;
    char p[3];
};

struct Task {
    char pad[0x20];
    E8 e[2];
};

void Task_SetEnabled(Task *task, unsigned char enabled)
{
    int i;
    for (i = 0; i < 2; i++)
        task->e[i].b = enabled;
}
