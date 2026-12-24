#include "game/material_anim.h"

extern "C" void MaterialAnim_ClearFlag(MaterialAnim *f, unsigned int m)
{
    f->flags &= ~m;
}
