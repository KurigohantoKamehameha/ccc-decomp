#include "game/bg_field.h"

extern "C" BgField *BgField_Get(int, int, int, int);

extern "C" void *BgField_GetCollisionList(int a, int b, int c, int d)
{
    BgField *p = BgField_Get(a, b, c, d);
    if (!p)
        return 0;
    return p->collisionList;
}
