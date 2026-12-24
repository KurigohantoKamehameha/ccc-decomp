#include "game/vec.h"
#include "game/angle_funcs.h"
#include "game/look_at_funcs.h"

extern "C" {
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
