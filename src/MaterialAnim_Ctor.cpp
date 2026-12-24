#include "game/material_anim.h"
#include "game/material_anim_funcs.h"

MaterialAnim *MaterialAnim_Ctor(MaterialAnim *materialAnim)
{
    materialAnim->data = 0;
    materialAnim->f4 = -1;
    materialAnim->flags = 0;
    return materialAnim;
}
