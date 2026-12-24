#include "game/var_funcs.h"
#include "game/save.h"

struct SaveVars {
    char pad0[0x33034];
    int flags[0x100];
    int vars[0x100];
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

int Var_AddClamp(int id, int add, int lo, int hi)
{
    ((SaveVars *)&g_Save)->vars[id] += add;
    ((SaveVars *)&g_Save)->vars[id] = Clamp(((SaveVars *)&g_Save)->vars[id], lo, hi);
    return ((SaveVars *)&g_Save)->vars[id];
}
