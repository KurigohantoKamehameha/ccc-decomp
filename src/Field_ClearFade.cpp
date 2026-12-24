#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

void Field_ClearFade(void)
{
    void *p = (void *)Field_Get();
    if (p)
        FieldScene_ClearFade((FieldScene *)p);
}
