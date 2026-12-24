#include "game/material_key.h"
#include "game/material_anim.h"

extern "C" void MaterialAnim_Relocate(MaterialAnim *);

extern "C" int MaterialAnim_SetData(MaterialAnim *r, MaterialAnimData *k)
{
    if (!k)
        return 0;
    r->data = k;
    MaterialAnim_Relocate(r);
    return 1;
}
