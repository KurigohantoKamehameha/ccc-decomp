#include "game/name_entry.h"
#include "game/libc_funcs.h"
#include "game/name_entry_funcs.h"

extern "C" char *g_NameEntryBlankName;

bool NameEntry_HasFamilyName(NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 16, g_NameEntryBlankName, 8) != 0;
}
