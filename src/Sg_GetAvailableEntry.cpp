#include "game/sg.h"
#include "game/flag_funcs.h"
#include "game/sg_funcs.h"
extern "C" {
typedef struct Entry {
    int flag;
    char pad[60];
} Entry;

Entry *Sg_GetAvailableEntry(Sg *menu, int row, int column, int arg3)
{
    Entry *entry;
    int flag;
    if (row < 0 || row >= 11 || column < 0 || column >= 2)
        goto failed;
    entry = (Entry *)((char *)((Entry(*)[2]) & menu->lines) + (row << 7));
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
