#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

int Mat4_Determinant(Mat4 *a, int b, int c, int d)
{
    return Vfpu_Mat4Determinant((int)a, b, c, d);
}
