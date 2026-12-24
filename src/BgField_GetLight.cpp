#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

void *BgField_GetLight(void)
{
    BgField *p = (BgField *)BgField_Get();
    if (!p)
        return 0;
    return p->light;
}
