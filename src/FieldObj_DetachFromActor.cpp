#include "game/field_obj.h"
extern "C" FieldObj *FieldObj_FindByName();

extern "C" void FieldObj_DetachFromActor(void)
{
    FieldObj *r0 = FieldObj_FindByName();
    if (r0 == 0) {
        return;
    }
    r0->attachActorId = -1;
    r0->attachBone = -1;
    return;
}
