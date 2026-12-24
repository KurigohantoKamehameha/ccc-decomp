#include "game/material_anim.h"

extern "C" void MaterialAnim_SetFlag(MaterialAnim *f, unsigned int m)
{
    f->flags |= m;
}
