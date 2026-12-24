#include "game/bg_field_funcs.h"

void BgField_DrawCurrentAnimated(int a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_DrawAnimatedPartList((BgField *)t, a, 4.0f);
}
