#include "game/name_entry.h"
#include "game/libc_funcs.h"
#include "game/name_entry_funcs.h"

extern "C" char *g_NameEntryBlankNick;

bool NameEntry_HasNick(NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 28, g_NameEntryBlankNick, 8) != 0;
}
