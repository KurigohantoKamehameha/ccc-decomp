#include "game/bg_field_funcs.h"

void BgField_ApplyCurrentParam(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ApplyParam((BgField *)p, a);
}
