#include "game/field_scene.h"

extern "C" FieldScene *Field_Get();

extern "C" void Field_ClearFlag(int p0)
{
    FieldScene *r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    r0->flags = (r0->flags & (~p0));
    return;
}
