#include "game/material_anim.h"
#include "game/file_funcs.h"
#include "game/material_anim_funcs.h"

void MaterialAnim_Release(MaterialAnim *materialAnim)
{
    if (materialAnim->data) {
        File_Free(materialAnim->data);
        materialAnim->data = 0;
    }
}
