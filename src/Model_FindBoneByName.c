#include "game/model.h"
#include "game/model_data.h"
typedef struct Item { char name[0xE0]; short id; char padE2[0xF0 - 0xE2]; } Item;


int strcmp(const char *a, const char *b);
int Model_FindBoneByName(Model *o, const char *name)
{
    Item *items = ((ModelData *)o->data)->bones;
    int i = 0;
    if (i < ((ModelData *)o->data)->boneCount) {
        Item *p = items + i;
        do {
            if (strcmp(p->name, name) == 0)
                return i;
            ++i;
            ++p;
        } while (i < ((ModelData *)o->data)->boneCount);
    }
    return -1;
}
