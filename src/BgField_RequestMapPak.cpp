#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

void BgField_RequestMapPak(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        Field_RequestMapPak(p, a);
}
