#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/field_settings_funcs.h"
#include "game/mem_funcs.h"
#include "game/field_map_globals.h"

void FieldMap_Dtor(FieldMap *map, int f)
{
    if (map) {
        map->vtable = (void *)FieldMap_vtable;
        FieldMap_DeleteModels(map);
        FieldSettings_Dtor(((char *)&map->bgParams), 2);
        if (f & 1)
            Mem_Free(map);
    }
}
