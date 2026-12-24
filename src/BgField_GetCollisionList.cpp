#include "game/bg_field.h"

extern "C" BgField *BgField_Get(int);

extern "C" void *BgField_GetCollisionList(int a)
{
    BgField *p = BgField_Get(a);
    if (!p)
        return 0;
    return p->collisionList;
}
