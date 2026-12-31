#include "game/addr.h"

int sceKernelMemset(Addr, int, int);
Addr func_0898464C(int a, int b, int c)
{
    return sceKernelMemset(a, b, c);
}
