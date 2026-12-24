#include "game/field_scene.h"
#include "game/field_funcs.h"

void Field_ClearFlag(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 == 0) {
        return;
    }
    r0->flags = (r0->flags & (~p0));
    return;
}
