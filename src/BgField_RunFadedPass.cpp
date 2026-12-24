#include "game/bg_field_funcs.h"

void BgField_RunFadedPass(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawFadedPass((BgField *)p);
}
