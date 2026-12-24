#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Vec3_NormalizeXZ(const void *arg0, void *arg1)
{
    float new_var2;
    float temp_f12;
    float new_var;
    float temp_f13;
    float var_f13;
    temp_f12 = *((float *)(((signed char *)arg0) + 0));
    temp_f13 = *((float *)(((signed char *)arg0) + 8));
    var_f13 = Vfpu_Sqrtf((temp_f12 * temp_f12) + (temp_f13 * temp_f13));
    if (var_f13 != 0.0f) {
        var_f13 = 1.0f / var_f13;
    }
    new_var2 = (float)((*((float *)(((signed char *)arg0) + 0))) * var_f13);
    new_var = (float)((*((float *)(((signed char *)arg0) + 8))) * var_f13);
    *((float *)(((signed char *)arg1) + 4)) = 0.0f;
    *((float *)(((signed char *)arg1) + 0)) = new_var2;
    *((float *)(((signed char *)arg1) + 8)) = new_var;
}
}
