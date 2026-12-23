#include "game/model.h"
#include "game/model_data.h"
typedef struct Item { char name[0xE0]; short id; char padE2[0xF0 - 0xE2]; } Item;


int Model_FindBoneIndex(Model *o, int id)
{
    ModelData *l = o->data;
    Item *items;
    int i;
    if (l == 0)
        return -1;
    items = l->bones;
    i = 0;
    if (i < l->boneCount) {
        Item *p = items;
        do {
            if (p->id == id)
                return i;
            ++i;
            ++p;
        } while (i < l->boneCount);
    }
    return -1;
}
