#include "game/material_anim.h"

extern "C" int MaterialAnim_HasFlag(MaterialAnim *materialAnim, unsigned int m)
{
    return (materialAnim->flags & m) != 0;
}
