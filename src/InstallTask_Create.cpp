#include "game/install_task_funcs.h"
#include "game/mem_funcs.h"
#include "game/install_task_globals.h"

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct X {
    char d[0x5F0];
    X(int, int, int, int, int, int, int, unsigned short);
};

int InstallTask_Create(int a, int b, int c, int d, int e, int f, int g, unsigned short h)
{
    if (!g_InstallTask)
        g_InstallTask = (InstallTask *)(new X(a, b, c, d, e, f, g, h));
    return g_InstallTask != 0;
}
