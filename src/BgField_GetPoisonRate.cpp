#include "game/bg_field.h"

extern "C" BgField *BgField_Get(int, int, int, int);

extern "C" void *BgField_GetPoisonRate(int a, int b, int c, int d)
{
    BgField *p = BgField_Get(a, b, c, d);
    if (!p)
        return 0;
    return ((char *)&p->poisonRate);
}
