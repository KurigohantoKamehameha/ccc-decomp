#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

void Field_StartFadeIn(void)
{
    void *p = (void *)Field_Get();
    if (p)
        FieldScene_StartFadeIn((FieldScene *)p);
}
