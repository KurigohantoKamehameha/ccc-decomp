#include "game/name_entry.h"

extern "C" int memcmp(const void *, const void *, unsigned);

extern "C" char *g_NameEntryBlankName;

extern "C" bool NameEntry_HasGivenName(struct NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 4, g_NameEntryBlankName, 8) != 0;
}
