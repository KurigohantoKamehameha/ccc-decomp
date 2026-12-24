#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

int BgField_GetId(void)
{
    BgField *r0 = (BgField *)BgField_Get();
    if (!(r0 == 0)) {
        return r0->id;
    }
    return -1;
}
