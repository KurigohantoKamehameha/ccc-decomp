#include "game/bg_field.h"

extern "C" BgField *BgField_Get(int, int, int, int);

extern "C" int BgField_GetShadowCollision(int a, int b, int c, int d)
{
    BgField *p = BgField_Get(a, b, c, d);
    if (!p)
        return 0;
    return ((int)p->shadowCollision);
}
