#include "game/sg.h"
#include "game/flag_funcs.h"
#include "game/sg_funcs.h"
extern "C" {
typedef struct SgEntry {
    int flag;
    char pad[60];
} SgEntry;

void *Sg_GetAvailableEntry(Sg *menu, int row, int column, int arg3)
{
    SgEntry *entry;
    int flag;
    if (row < 0 || row >= 11 || column < 0 || column >= 2)
        goto failed;
    entry = (SgEntry *)((char *)((SgEntry(*)[2]) & menu->lines) + (row << 7));
    entry = (SgEntry *)((char *)entry + (column << 6));
    flag = entry->flag;
    if (flag < 0 || Flag_Get(flag))
        goto found;
failed:
    return 0;
found:
    return entry;
}
}
