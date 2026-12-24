#include "game/vec.h"
#include "game/effect.h"
extern "C" Effect *FieldEffect_FindById(void);

extern "C" void FieldEffect_SetScaleById(float f, float arg1)
{
    Effect *o = FieldEffect_FindById();
    if (o) {
        Vec3 t;
        t.x = f;
        t.y = f;
        t.z = f;
        o->scale = t;
    }
}
