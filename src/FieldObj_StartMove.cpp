#include "game/vec.h"
#include "game/field_obj.h"

extern "C" {
void FieldObj_StartMove(struct FieldObj *o, struct Vec3W *v, int x)
{
    (*(Vec3W *)&o->moveFrom) = (*(Vec3W *)&o->position);
    (*(Vec3W *)&o->moveTo) = *v;
    o->moveTime = 0;
    o->moveDuration = x;
}
}
