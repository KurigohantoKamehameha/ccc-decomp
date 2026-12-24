#include "game/field_map.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldMap_NewModels(void *);
int func_0895BD24(void *);
extern int FieldMap_vtable;

void *FieldMap_Ctor(FieldMap *map)
{
    map->vtable = &FieldMap_vtable;
    map->models = 0;
    map->script = 0;
    func_0895BD24(((void *)((char *)map->bgParams)));
    map->fadeLength = -1;
    map->fadeTime = 0;
    map->fadeFrom = 0;
    map->fadeTo = 0;
    map->color = 0;
    map->extraFile = 0;
    map->mapId = -1;
    FieldMap_NewModels(map);
    return map;
}

#ifdef __cplusplus
}
#endif
