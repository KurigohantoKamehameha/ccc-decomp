#include "game/sg_funcs.h"

int Sg_IsUnlocked(int state, int id, int c, int d)
{
    if (Sg_GetUnlockedEntryLayout((Sg *)state, id, c, d))
        return 1;
    return 0;
}
