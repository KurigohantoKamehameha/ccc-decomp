#include "game/name_entry.h"
#include "game/char_table_funcs.h"
#include "game/name_entry_funcs.h"

extern "C" {
typedef struct T {
    int a;
    int b;
} T;

int NameEntry_GetScrollRows(NameEntry *entry)
{
    T t;
    int r = 0;
    t.a = 0;
    t.b = 0;
    if (NameEntry_FindKanjiRow(entry, (const char *)entry->kanjiKey, (unsigned int *)&t) == 1) {
        int v = CharTable_GetRowLength(entry->kanjiTable, t.a);
        if (v >= 100)
            r = v / 20 + (v % 20 > 0) - 5;
    }
    return r;
}
}
