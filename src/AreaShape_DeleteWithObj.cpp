#include "game/area_shape.h"

extern "C" int FieldObj_Delete(FieldObj *);
extern "C" int AreaShape_Delete(AreaShape *);

extern "C" void AreaShape_DeleteWithObj(AreaShape *p0)
{
    if (!(p0 == 0)) {
        if (!(p0->fieldObj == 0)) {
            FieldObj_Delete(p0->fieldObj);
        }
        AreaShape_Delete(p0);
    }
    return;
}
