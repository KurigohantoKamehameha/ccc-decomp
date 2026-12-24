#include "game/material_key.h"
#include "game/material_anim.h"
#include "game/material_anim_funcs.h"

int MaterialAnim_SetData(MaterialAnim *materialAnim, MaterialAnimData *materialAnimData)
{
    if (!materialAnimData)
        return 0;
    materialAnim->data = materialAnimData;
    MaterialAnim_Relocate(materialAnim);
    return 1;
}
