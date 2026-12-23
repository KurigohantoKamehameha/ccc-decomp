#include "game/funcs.h"
extern "C" {

typedef struct {
    char pad[0x30];
    int flag;
} Item;
typedef struct {
    char pad[0x3630];
    int list[27];
    int count;
} State;
extern Item *Sg_GetEntryLayout(State *, int);
extern int func_088A46A4(int);
Item *Sg_GetUnlockedEntryLayout(State *state, int id)
{
    Item *item = Sg_GetEntryLayout(state, id);
    if (!item) {
        return 0;
    }
    if (Flag_Get(0x71)) {
        int group = 9;
        if (id >= 0 && id < state->count) {
            unsigned int listAddress = (unsigned int)&state->list;
            unsigned int offset = (unsigned int)id << 2;
            group = *(int *)(listAddress + offset);
        }
        if (func_088A46A4(group)) {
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
