#include "game/bg_field_funcs.h"

void BgField_DrawCurrentFrontModels(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_DrawFrontModels((BgField *)p);
}
