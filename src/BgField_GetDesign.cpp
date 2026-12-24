#include "game/bg_field.h"
#include "game/bg_field_funcs.h"

int BgField_GetDesign(void)
{
    BgField *p = (BgField *)BgField_Get();
    if (!p)
        return 0;
    return ((int)p->design);
}
