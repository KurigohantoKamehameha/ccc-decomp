#include "game/material_anim.h"

extern "C" MaterialAnim *MaterialAnim_Ctor(MaterialAnim *f)
{
    f->data = 0;
    f->f4 = -1;
    f->flags = 0;
    return f;
}
