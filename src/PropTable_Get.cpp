#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"

struct S1;

struct S1 {
    int props[1];
};

int PropTable_Get(int p0)
{
    if (((S1 *)g_PropModels) == 0) {
        return 0;
    }
    return ((S1 *)g_PropModels)->props[p0];
}
