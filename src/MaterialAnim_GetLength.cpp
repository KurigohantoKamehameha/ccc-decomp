#include "game/material_key.h"
#include "game/material_anim.h"

extern "C" float MaterialAnim_GetLength(MaterialAnim *materialAnim)
{
    if (!((MaterialAnimData *)materialAnim->data))
        return 0.0f;
    return ((MaterialAnimData *)materialAnim->data)->length - 1.0f;
}
