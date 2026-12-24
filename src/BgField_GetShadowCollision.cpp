#include "game/bg_field.h"

extern "C" BgField *BgField_Get();

extern "C" int BgField_GetShadowCollision(void)
{
    BgField *p = BgField_Get();
    if (!p)
        return 0;
    return ((int)p->shadowCollision);
}
