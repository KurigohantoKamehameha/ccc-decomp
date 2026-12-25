#include "game/effect.h"
#include "game/field_effect_funcs.h"

void FieldEffect_SetScaleById(int id, float scale)
{
    Effect *effect = FieldEffect_FindById(id);
    if (effect) {
        Vec3 vec;
        vec.x = scale;
        vec.y = scale;
        vec.z = scale;
        effect->scale = vec;
    }
}
