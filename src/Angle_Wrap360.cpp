#include "game/angle_funcs.h"
#include "game/libc_funcs.h"

float Angle_Wrap360(float a0)
{
    if (a0 >= 0.0f && a0 < 360.0f) {
        return a0;
    } else {
        float v = (float)fmod((double)a0, 360.0);
        if (v < 0.0f) {
            v += 360.0f;
        } else if (v > 360.0f) {
            v -= 360.0f;
        }
        return v;
    }
}
