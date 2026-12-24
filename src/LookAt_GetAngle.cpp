#include "game/vec.h"

extern "C" {
extern float Angle_GetPitch(float, float, float);
extern float Angle_FromXZ(float, float, float);

void LookAt_GetAngle(int mode, const Vec3 *a, const Vec3 *b, const void *unused, float *out)
{
    switch (mode) {
    case 0:
        *out = Angle_GetPitch(a->x - b->x, a->y - b->y, a->z - b->z);
        break;
    case 1:
        *out = Angle_FromXZ(a->x - b->x, a->y - b->y, a->z - b->z);
        break;
    }
}
}
