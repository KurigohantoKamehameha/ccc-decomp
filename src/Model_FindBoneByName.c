#include "game/model.h"

typedef struct Item { char name[0xE0]; short id; char padE2[0xF0 - 0xE2]; } Item;
typedef struct List { int count; Item *items; } List;

int strcmp(const char *a, const char *b);
int Model_FindBoneByName(Model *o, const char *name)
{
    Item *items = ((List *)o->data)->items;
    int i = 0;
    if (i < ((List *)o->data)->count) {
        Item *p = items + i;
        do {
            if (strcmp(p->name, name) == 0)
                return i;
            ++i;
            ++p;
        } while (i < ((List *)o->data)->count);
    }
    return -1;
}
