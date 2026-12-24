#include "game/vec.h"

extern "C" {
float Angle_ToRad(void);
float cosf(float);
float sinf(float);

void Angle_RotateY(struct Vec3 *out, struct Vec3 *in)
{
    struct Vec3 r;
    float a = Angle_ToRad();
    r.x = in->x * cosf(a) + in->z * sinf(a);
    r.y = in->y;
    r.z = in->z * cosf(a) - in->x * sinf(a);
    *out = r;
}
}
