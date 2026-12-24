#include "game/funcs.h"
#include "game/material_anim.h"

extern "C" void MaterialAnim_Release(MaterialAnim *materialAnim)
{
    if (materialAnim->data) {
        File_Free((int)(materialAnim->data));
        materialAnim->data = 0;
    }
}
