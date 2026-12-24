#include "game/material_anim.h"

extern "C" void MaterialAnim_SetFlag(MaterialAnim *materialAnim, unsigned int m)
{
    materialAnim->flags |= m;
}
