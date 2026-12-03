#include "game/save.h"
void func_08827D2C(void *, int);
void func_08827DC8(void *, int, int);
void func_0881788C(void *p)
{
    func_08827D2C(p, 0);
    if (g_GameState.flags & 0x40)
        func_08827DC8(p, 1, 0);
    else
        func_08827DC8(p, 0, 0);
}
