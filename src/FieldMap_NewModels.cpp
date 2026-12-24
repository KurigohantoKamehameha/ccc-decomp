#include "game/field_map.h"

extern "C" {
BgFieldModel *__vec_new(void *, int, int, void *(*)(void *));
void *FieldModelSlot_Ctor(void *);

void FieldMap_NewModels(FieldMap *map)
{
    int i;
    map->models = __vec_new(0, 5, sizeof(BgFieldModel), FieldModelSlot_Ctor);
    for (i = 0; i < 5; i++)
        map->models[i].flags = 0;
}
}
