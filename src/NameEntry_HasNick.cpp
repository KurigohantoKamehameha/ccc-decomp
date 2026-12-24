#include "game/name_entry.h"

extern "C" int memcmp(const void *, const void *, unsigned);

extern "C" char *g_NameEntryBlankNick;

extern "C" bool NameEntry_HasNick(struct NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 28, g_NameEntryBlankNick, 8) != 0;
}
