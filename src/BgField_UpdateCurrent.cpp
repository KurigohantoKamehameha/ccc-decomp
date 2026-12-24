#include "game/bg_field_funcs.h"

void BgField_UpdateCurrent(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_Update((BgField *)p);
}
