#include "game/name_entry_funcs.h"

extern "C" int g_NameEntry;

int NameEntry_IsDone(void)
{
    return g_NameEntry;
}
