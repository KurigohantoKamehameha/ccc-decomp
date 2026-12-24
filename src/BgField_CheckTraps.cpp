#include "game/bg_field_funcs.h"

void BgField_CheckTraps(int a)
{
    void *t = (void *)BgField_Get();
    if (t)
        BgField_CheckTrapsAt((BgField *)t, (Actor *)a, 4.0f);
}
