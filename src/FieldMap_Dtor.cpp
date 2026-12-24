#include "game/funcs.h"
#include "game/field_map.h"
extern "C" char FieldMap_vtable[1];
extern "C" void FieldMap_DeleteModels(void *);
extern "C" void FieldSettings_Dtor(void *, int);

extern "C" void FieldMap_Dtor(struct FieldMap *map, int f)
{
    if (map) {
        map->vtable = (void *)FieldMap_vtable;
        FieldMap_DeleteModels(map);
        FieldSettings_Dtor(((char *)&map->bgParams), 2);
        if (f & 1)
            Mem_Free(map);
    }
}
