#include "game/field_obj.h"
#include "game/field_obj_funcs.h"

void FieldObj_AttachToActor(int p0, int p1, int p2, int p3)
{
    FieldObj *r0 = FieldObj_FindByName((const char *)p0, p1);
    if (r0 == 0) {
        return;
    }
    r0->attachActorId = p2;
    r0->attachBone = p3;
    return;
}
