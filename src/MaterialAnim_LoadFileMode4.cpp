#include "game/material_key.h"
#include "game/material_anim.h"
#include "game/file_funcs.h"
#include "game/material_anim_funcs.h"

void MaterialAnim_LoadFileMode4(MaterialAnim *materialAnim, char *src)
{
    materialAnim->data = File_Load(src, 4, 0, -1, 0, 0);
    MaterialAnim_Relocate(materialAnim);
}
