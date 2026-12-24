#include "game/var_funcs.h"

struct SaveVars {
    char pad0[0x33034];
    int flags[0x100];
    int vars[0x100];
};

extern "C" SaveVars g_Save;

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int Var_AddClamp(int id, int add, int lo, int hi)
{
    g_Save.vars[id] += add;
    g_Save.vars[id] = Clamp(g_Save.vars[id], lo, hi);
    return g_Save.vars[id];
}
