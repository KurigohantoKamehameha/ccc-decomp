#include "game/model.h"

typedef struct Item { char name[0xE0]; short id; char padE2[0xF0 - 0xE2]; } Item;
typedef struct List { int count; Item *items; } List;

int Model_FindBoneIndex(Model *o, int id)
{
    List *l = o->data;
    Item *items;
    int i;
    if (l == 0)
        return -1;
    items = l->items;
    i = 0;
    if (i < l->count) {
        Item *p = items;
        do {
            if (p->id == id)
                return i;
            ++i;
            ++p;
        } while (i < l->count);
    }
    return -1;
}
