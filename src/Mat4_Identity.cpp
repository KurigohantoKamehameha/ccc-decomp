#include "game/mat4_funcs.h"
#include "game/vfpu_funcs.h"

void Mat4_Identity(Mat4 *a)
{
    Vfpu_Mat4Identity(a);
}
