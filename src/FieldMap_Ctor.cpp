#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/field_settings_funcs.h"
#include "game/field_map_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *FieldMap_Ctor(FieldMap *map)
{
    map->vtable = &FieldMap_vtable;
    map->models = 0;
    map->script = 0;
    FieldSettings_Ctor(((void *)((char *)map->bgParams)));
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
