#include "game/field_obj.h"
#include "game/field_obj_funcs.h"

void FieldObj_DetachFromActor(int *arg0, int arg1)
{
    FieldObj *r0 = FieldObj_FindByName((const char *)arg0, arg1);
    if (r0 == 0) {
        return;
    }
    r0->attachActorId = -1;
    r0->attachBone = -1;
    return;
}
