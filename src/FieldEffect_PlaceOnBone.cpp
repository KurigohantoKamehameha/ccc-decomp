#include "game/vec.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/mat4_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
int FieldEffect_PlaceOnBone(Effect *o, int arg1)
{
    Mat4 m;
    Vfpu_Mat4Identity(&m);
    if (o) {
        Mat4 r;
        Model_GetWorldMatrixById((Model *)(((char *)o->target) + 0x3F0), o->bone, &m);
        Mat4_Set((Mat4A *)r.m, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10], m.m[11],
            m.m[12], m.m[13], m.m[14], m.m[15]);
        Mat4_NormalizeAxes(&r);
        {
            Mat4 *q = &r;
            m = *q;
        }
    }
    Effect_SetMatrix(o, &m);
    return 1;
}
}
