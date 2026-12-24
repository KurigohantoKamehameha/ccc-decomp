#include "game/material_anim.h"
#include "game/material_anim_funcs.h"

int MaterialAnim_HasFlag(MaterialAnim *materialAnim, unsigned int m)
{
    return (materialAnim->flags & m) != 0;
}
