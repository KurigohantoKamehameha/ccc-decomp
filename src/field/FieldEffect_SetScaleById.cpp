#include "game/effect.h"
#include "game/field_effect_funcs.h"

void FieldEffect_SetScaleById(int id, float scale)
{
    Effect *effect = FieldEffect_FindById(id);
    if (effect) {
        Vec3 t;
        t.x = scale;
        t.y = scale;
        t.z = scale;
        effect->scale = t;
    }
}
