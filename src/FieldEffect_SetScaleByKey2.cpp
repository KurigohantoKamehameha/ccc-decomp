#include "game/vec.h"
#include "game/effect.h"
extern "C" Effect *FieldEffect_FindByKey2(void);

extern "C" void FieldEffect_SetScaleByKey2(float f, float arg1)
{
    Effect *o = FieldEffect_FindByKey2();
    if (o) {
        Vec3 t;
        t.x = f;
        t.y = f;
        t.z = f;
        o->scale = t;
    }
}
