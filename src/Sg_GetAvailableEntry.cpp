#include "game/funcs.h"
extern "C" {

typedef struct Entry {
    int flag;
    char pad[60];
} Entry;
typedef struct Menu {
    char pad[0x820];
    Entry entries[11][2];
} Menu;
Entry *Sg_GetAvailableEntry(Menu *menu, int row, int column)
{
    Entry *entry;
    int flag;
    if (row < 0 || row >= 11 || column < 0 || column >= 2)
        goto failed;
    entry = (Entry *)((char *)menu->entries + (row << 7));
    entry = (Entry *)((char *)entry + (column << 6));
    flag = entry->flag;
    if (flag < 0 || Flag_Get(flag))
        goto found;
failed:
    return 0;
found:
    return entry;
}
}
