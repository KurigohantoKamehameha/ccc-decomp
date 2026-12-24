#include "game/prop_table_funcs.h"

struct S1;

struct S1 {
    int props[1];
};

extern "C" S1 *g_PropModels;

int PropTable_Get(int p0)
{
    if (g_PropModels == 0) {
        return 0;
    }
    return g_PropModels->props[p0];
}
