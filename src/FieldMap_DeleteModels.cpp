#include "game/field_map.h"
#include "game/field_map_funcs.h"

extern "C" char FieldModelSlot_Dtor[];
extern "C" int __vec_delete(int, int, int, void *, int, int);

void FieldMap_DeleteModels(FieldMap *map)
{
    FieldMap_Release(map);
    if ((*(int *)&map->models) == 0) {
        return;
    }
    __vec_delete((*(int *)&map->models), -1, 0x6C0, (&FieldModelSlot_Dtor), 1, 0);
    (*(int *)&map->models) = 0;
}
