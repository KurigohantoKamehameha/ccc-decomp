#include "game/bg_field_funcs.h"

void BgField_RunOpaquePass(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawOpaquePass((BgField *)p);
}
