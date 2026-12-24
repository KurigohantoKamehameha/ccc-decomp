#include "game/area_shape.h"

extern "C" int FieldObj_Delete(FieldObj *);
extern "C" int AreaShape_Delete(AreaShape *);

extern "C" void AreaShape_DeleteWithObj(AreaShape *areaShape)
{
    if (!(areaShape == 0)) {
        if (!(areaShape->fieldObj == 0)) {
            FieldObj_Delete(areaShape->fieldObj);
        }
        AreaShape_Delete(areaShape);
    }
    return;
}
