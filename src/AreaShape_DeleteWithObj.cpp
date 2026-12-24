#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/field_obj_funcs.h"

void AreaShape_DeleteWithObj(AreaShape *areaShape)
{
    if (!(areaShape == 0)) {
        if (!(areaShape->fieldObj == 0)) {
            FieldObj_Delete(areaShape->fieldObj);
        }
        AreaShape_Delete(areaShape);
    }
    return;
}
