#include "game/sg_entry_funcs.h"

extern "C" int g_SgFlag71Entries[1];

int SgEntry_IsUnlockedByFlag71(int k)
{
    for (unsigned i = 0; i < 6; i++)
        if (k == g_SgFlag71Entries[i])
            return 1;
    return 0;
}
