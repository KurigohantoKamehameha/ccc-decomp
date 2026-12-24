#include "game/bg_field.h"

extern "C" BgField *BgField_Get();

extern "C" void *BgField_GetPoisonRate(void)
{
    BgField *p = BgField_Get();
    if (!p)
        return 0;
    return ((char *)&p->poisonRate);
}
