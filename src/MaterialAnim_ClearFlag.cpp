#include "game/material_anim.h"
#include "game/material_anim_funcs.h"

void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, unsigned int m)
{
    materialAnim->flags &= ~m;
}
