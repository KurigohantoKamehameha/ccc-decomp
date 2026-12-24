#include "game/material_anim.h"

extern "C" void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, unsigned int m)
{
    materialAnim->flags &= ~m;
}
