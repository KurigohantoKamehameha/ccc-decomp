#include "game/bg_field.h"

extern "C" BgField *BgField_Get();

extern "C" int BgField_GetBaseAmbient(void)
{
    BgField *p = BgField_Get();
    if (!p)
        return 0;
    return p->baseAmbient;
}
