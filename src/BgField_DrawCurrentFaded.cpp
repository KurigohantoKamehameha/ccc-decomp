#include "game/bg_field_funcs.h"

void BgField_DrawCurrentFaded(int a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_DrawFadedPartList((BgField *)t, a, 4.0f);
}
