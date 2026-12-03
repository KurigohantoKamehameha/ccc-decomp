extern "C" {
#include "game/types.h"

extern void func_08846EC0(Mat4 *m, void *a);
void func_08842908(void *a, Vec3 *out)
{
    Mat4 m;
    func_08846EC0(&m, a);
    float x = m.m[12], y = m.m[13], z = m.m[14]; out->x = x; out->y = y; out->z = z;
}

}
