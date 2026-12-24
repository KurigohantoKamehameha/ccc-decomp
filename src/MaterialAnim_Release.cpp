#include "game/funcs.h"
#include "game/material_anim.h"

extern "C" void MaterialAnim_Release(MaterialAnim *r)
{
    if (r->data) {
        File_Free((int)(r->data));
        r->data = 0;
    }
}
