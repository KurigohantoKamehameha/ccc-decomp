#include "game/save.h"

struct S1 {
    char pad0[0x7C];
    int f7C;
};

struct S2 {
    char pad0[0x4];
    int f4;
    int f8;
};

extern "C" void func_08806800(int p0)
{
    ((S1 *)&g_Save)->f7C = p0;
    ((S2 *)&g_GameState)->f8 = -1;
    ((S2 *)&g_GameState)->f4 = (((S2 *)&g_GameState)->f4 | 0x200);
}
