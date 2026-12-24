#include "game/name_entry.h"

extern "C" {

extern char *g_NameEntryBlankChar;
extern char g_NameEntryTableChar[3];
char *StringList_Find(int, int);
void *memset(void *, int, unsigned int);
unsigned int strlen(const char *);
int memcmp(const void *, const void *, unsigned int);
}

inline bool Lt(int r)
{
    return r < 19;
}

extern "C" char *NameEntry_GetTableChar(NameEntry *entry, int mode)
{
    int id = (*(int *)&entry->strings);
    if (!id)
        return 0;
    int n = entry->column;
    int page9 = entry->tab;
    n -= 1;
    if (n < 0)
        return 0;
    int W = 5;
    int base = 0;
    int row = n / W * W + page9;
    bool ok;
    switch (mode) {
    case 0:
        base = 0;
        ok = Lt(row);
        if (!ok)
            return 0;
        break;
    case 1:
        base = 19;
        ok = Lt(row);
        if (!ok)
            return 0;
        break;
    case 2:
        base = 38;
        break;
    case 3:
        return 0;
    }
    char *t = StringList_Find(id, base + row);
    if (!t)
        return 0;
    memset(g_NameEntryTableChar, 0, 3);
    int k = n % W * 2;
    if (!(k < (int)strlen(t)))
        return 0;
    char *c = t;
    c += k;
    g_NameEntryTableChar[0] = c[0];
    g_NameEntryTableChar[1] = c[1];
    if (!memcmp(g_NameEntryTableChar, g_NameEntryBlankChar, 2))
        return 0;
    return g_NameEntryTableChar;
    return 0;
}
