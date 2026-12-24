#include "game/bg_field_funcs.h"

void BgField_RunAnimatedPass(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawAnimatedPass((BgField *)p);
}
