#include "game/funcs.h"
#include "game/sg.h"
extern "C" {

typedef struct Item
{
    char pad[0x30];
    int flag;
} Item;

extern Item *Sg_GetEntryLayout(Sg *, int);
extern int SgEntry_IsUnlockedByFlag71(int);

Item *Sg_GetUnlockedEntryLayout(Sg *state, int id, int arg2, int arg3)
{
    Item *item = Sg_GetEntryLayout(state, id);
    if (!item) {
        return 0;
    }
    if (Flag_Get(0x71)) {
        int group = 9;
        if (id >= 0 && id < state->entryCount) {
            unsigned int listAddress = (unsigned int)&state->entryIds;
            unsigned int offset = (unsigned int)id << 2;
            group = *(int *)(listAddress + offset);
        }
        if (SgEntry_IsUnlockedByFlag71(group)) {
            return item;
        }
    }
    int flag = item->flag;
    if (flag < 0 || Flag_Get(flag)) {
        return item;
    }
    return 0;
}
}
