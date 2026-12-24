#include "game/material_key.h"
#include "game/material_anim.h"

extern "C" float MaterialAnim_GetLength(MaterialAnim *r)
{
    if (!((MaterialAnimData *)r->data))
        return 0.0f;
    return ((MaterialAnimData *)r->data)->length - 1.0f;
}
