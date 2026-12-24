#include "game/field_obj.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"

extern "C" {
int AreaShape_RemoveGroup(void *a, int k)
{
    AreaShape *p = AreaShape_FindByGroup((int)a);
    if (p) {
        if (k)
            ((FieldObj *)p->fieldObj)->flags |= 0x40020;
        else
            ((FieldObj *)p->fieldObj)->flags |= 0x200020;
        AreaShape_Delete(p);
        return 1;
    }
    return 0;
}
}
