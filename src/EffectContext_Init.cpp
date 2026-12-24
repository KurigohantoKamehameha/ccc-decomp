#include "game/vec.h"
#include "game/effect_context_funcs.h"
#include "game/math_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_context_globals.h"

extern "C" {

void EffectContext_Init(void)
{
    Mat4 *m = ((Mat4 *)&g_EffectContext);
    Mat4 *a, *b;
    Vfpu_Mat4Identity(&m[0]);
    Vfpu_Mat4Identity(&m[1]);
    a = &m[2];
    Vfpu_Mat4Identity(a);
    b = &m[3];
    Vfpu_Mat4Identity(b);
    sceVfpuMatrix4RotX(a, a, Math_DegToRad(-90.0f));
    sceVfpuMatrix4RotY(b, b, Math_DegToRad(90.0f));
}
}
