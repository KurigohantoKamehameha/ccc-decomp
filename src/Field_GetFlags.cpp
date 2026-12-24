#include "game/field_scene.h"
#include "game/field_funcs.h"

int Field_GetFlags(void)
{
    int ret;
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        ret = r0->flags;
    } else {
        ret = 0x0;
    }
    return ret;
}
