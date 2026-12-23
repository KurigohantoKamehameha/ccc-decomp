#include "game/model.h"
#include "game/model_data.h"
extern "C" {
extern int strcmp(const char *, const char *);
int Model_FindMaterialIndex(Model *o, const char *name)
{
    int r = -1;
    int i;
    if (((ModelData *)o->data) && ((ModelData *)o->data)->materials) {
        for (i = 0; i < ((ModelData *)o->data)->materialCount; i++) {
            if (strcmp(((ModelData *)o->data)->materials[i].name, name) == 0) {
                r = i;
                break;
            }
        }
    }
    return r;
}

}
