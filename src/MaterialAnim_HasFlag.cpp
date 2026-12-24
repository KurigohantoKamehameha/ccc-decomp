#include "game/material_anim.h"

extern "C" int MaterialAnim_HasFlag(MaterialAnim *f, unsigned int m)
{
    return (f->flags & m) != 0;
}
