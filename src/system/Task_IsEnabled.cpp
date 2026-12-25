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

unsigned char Task_IsEnabled(Task *task)
{
    unsigned char result = 0;
    int i;
    for (i = 0; i < 2; i++)
        result = result || task->e[i].b;
    return result;
}
