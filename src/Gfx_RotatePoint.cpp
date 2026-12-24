#include "game/gfx_funcs.h"
#include "game/vfpu_funcs.h"

void Gfx_RotatePoint(float *x, float *y, float t)
{
    float c = Vfpu_Cosf(t);
    float s = Vfpu_Sinf(t);
    float nx = *x * c - *y * s;
    float ny = *x * s + *y * c;
    *x = nx;
    *y = ny;
}
