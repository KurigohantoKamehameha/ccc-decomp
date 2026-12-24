#include "game/sg.h"
#include "game/flag_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_funcs.h"
#include "game/story_flags.h"
extern "C" {
typedef struct Item {
    char pad[0x30];
    int flag;
} Item;

Item *Sg_GetUnlockedEntryLayout(Sg *state, int id)
{
    Item *item = (Item *)Sg_GetEntryLayout(state, id);
    if (!item) {
        return 0;
    }
    if (Flag_Get(FLAG_GAME_CLEARED)) {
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
