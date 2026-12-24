#include "game/vec.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"

extern "C" {
void FieldObj_StartMove(FieldObj *fieldObj, Vec3W *v, int x)
{
    (*(Vec3W *)&fieldObj->moveFrom) = (*(Vec3W *)&fieldObj->position);
    (*(Vec3W *)&fieldObj->moveTo) = *v;
    fieldObj->moveTime = 0;
    fieldObj->moveDuration = x;
}
}
