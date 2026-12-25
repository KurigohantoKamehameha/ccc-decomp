#include "game/save.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"

void Var_Set(int param_1, unsigned int param_2)
{
    *(unsigned int *)(param_1 * 4 + 0x8b2924c) = param_2;
    return;
}

unsigned int Var_Get(int param_1)
{
    return *(unsigned int *)(param_1 * 4 + 0x8b2924c);
}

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

void Var_CountItemUse(int add)
{
    Var_AddClamp(VAR_ITEMS_USED, add, 0, (int)((0x98967F)));
}
