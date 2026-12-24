#include "game/bg_field_funcs.h"

void BgField_UpdateCurrentVisibility(void *a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_UpdatePartFades((BgField *)t, (Vec3WA *)a, 4.0f);
}
