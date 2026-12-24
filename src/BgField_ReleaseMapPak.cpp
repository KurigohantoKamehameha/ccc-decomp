#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"

void BgField_ReleaseMapPak(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        Field_ReleaseMapPak(p);
}
