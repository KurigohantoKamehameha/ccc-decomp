#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/field_model_slot_funcs.h"

extern "C" {
BgFieldModel *__vec_new(void *, int, int, void *(*)(void *));

void FieldMap_NewModels(FieldMap *map)
{
    int i;
    map->models = __vec_new(0, 5, sizeof(BgFieldModel), FieldModelSlot_Ctor);
    for (i = 0; i < 5; i++)
        map->models[i].flags = 0;
}
}
