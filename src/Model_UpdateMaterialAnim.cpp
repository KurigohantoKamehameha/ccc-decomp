#include "game/model.h"
#include "game/material_anim_funcs.h"
#include "game/model_funcs.h"
#include "game/chara_anim_paks_globals.h"

extern "C" {

void Model_UpdateMaterialAnim(Model *o)
{
    float len;
    if (o->materialAnim && !o->materialPaused) {
        o->materialTime += o->materialSpeed * o->materialSpeedScale;
        len = MaterialAnim_GetLength((MaterialAnim *)o->materialAnim);
        if (len < o->materialTime) {
            if (!MaterialAnim_HasFlag((MaterialAnim *)o->materialAnim, (unsigned int)D_089BE5A8))
                len = 0.0f;
            o->materialTime = len;
        }
    }
}
}
