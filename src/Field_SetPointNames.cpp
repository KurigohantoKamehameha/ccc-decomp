#include "game/field_scene.h"
#include "game/field_funcs.h"

void Field_SetPointNames(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        r0->pointNames = (void *)(p0);
        return;
    }
    return;
}
