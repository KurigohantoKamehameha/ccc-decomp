#include "game/field_obj.h"
extern "C" FieldObj *FieldObj_FindByName();

extern "C" void FieldObj_AttachToActor(int p0, int p1, int p2, int p3)
{
    FieldObj *r0 = FieldObj_FindByName();
    if (r0 == 0) {
        return;
    }
    r0->attachActorId = p2;
    r0->attachBone = p3;
    return;
}
