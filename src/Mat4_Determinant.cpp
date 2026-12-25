#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

float Mat4_Determinant(Mat4 *m)
{
    return Vfpu_Mat4Determinant(m);
}
