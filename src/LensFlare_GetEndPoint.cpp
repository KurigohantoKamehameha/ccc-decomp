#include "game/vec.h"
#include "game/lens_flare_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void LensFlare_GetEndPoint(Vec3 *out, const Vec3 *p)
{
    Vec3 d;
    Vec3 c;
    c.x = 240.0f;
    c.y = 136.0f;
    c.z = 0.0f;
    Vfpu_Vec3Sub(&d, &c, (void *)p);
    d.z = 0.0f;
    Vfpu_Vec3Normalize(&d, &d);
    Vfpu_Vec3Scale(out, &d, 552.0f);
    Vfpu_Vec3Add(out, out, (void *)p);
    if (out->x < 0.0f)
        out->x = 0.0f;
    if (out->x > 480.0f)
        out->x = 480.0f;
    if (out->y < 0.0f)
        out->y = 0.0f;
    if (out->y > 272.0f)
        out->y = 272.0f;
}
}
