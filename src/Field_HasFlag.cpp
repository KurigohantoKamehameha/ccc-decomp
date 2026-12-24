#include "game/field_scene.h"

extern "C" FieldScene *Field_Get();

extern "C" int Field_HasFlag(int p0)
{
    int ret;
    FieldScene *r0 = Field_Get();
    if (r0 == 0) {
        ret = 0x0;
    } else {
        ret = ((r0->flags & p0) != 0);
    }
    return ret;
}
