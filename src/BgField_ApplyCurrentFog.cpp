#include "game/bg_field_funcs.h"

void BgField_ApplyCurrentFog(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ApplyFog((BgField *)p);
}
