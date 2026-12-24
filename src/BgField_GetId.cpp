#include "game/bg_field.h"

extern "C" BgField *BgField_Get();

extern "C" int BgField_GetId(void)
{
    BgField *r0 = BgField_Get();
    if (!(r0 == 0)) {
        return r0->id;
    }
    return -1;
}
