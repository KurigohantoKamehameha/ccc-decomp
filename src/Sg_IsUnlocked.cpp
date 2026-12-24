#include "game/sg_funcs.h"

int Sg_IsUnlocked(int state, int id)
{
    if (Sg_GetUnlockedEntryLayout((Sg *)state, id))
        return 1;
    return 0;
}
