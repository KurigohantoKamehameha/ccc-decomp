#include "game/effect.h"
#include "game/field_effect_funcs.h"

void FieldEffect_SetScaleByKey2(int key, float scale)
{
    Effect *effect = FieldEffect_FindByKey2(key);
    if (effect) {
        Vec3 vec;
        vec.x = scale;
        vec.y = scale;
        vec.z = scale;
        effect->scale = vec;
    }
}
