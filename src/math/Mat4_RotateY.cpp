#include "game/vfpu_funcs.h"
#include "game/mat4_funcs.h"

void Mat4_RotateY(Mat4 *p0, float arg1)
{
    sceVfpuMatrix4RotY(p0, p0, arg1);
}
