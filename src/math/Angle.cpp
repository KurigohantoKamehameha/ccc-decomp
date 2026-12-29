#include "game/angle.h"
#include "game/angle_funcs.h"
#include "game/angle_globals.h"
#include "game/libc_funcs.h"
#include "game/vec.h"

extern "C" {
extern float func_089896DC(float, float);
extern float sqrtf(float);
extern struct Vec3 D_08B6C478;
extern char D_08A29A60[1];
extern void __record_needed_destruction(void *);
}

float Angle_ToRad(float x)
{
    return x * DEG_TO_RAD;
}

float Angle_ToDeg(float x)
{
    return x * RAD_TO_DEG;
}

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

float Angle_FromXZ(float a, float b, float c)
{
    return Angle_ToDeg(func_089896DC(a, c));
}

float Angle_GetPitch(float x, float y, float z)
{
    float l = Angle_GetLength(x, y, z);
    if (l == 0.0f)
        return 0.0f;
    float c = y / l;
    if (c >= 1.0f)
        c = 1.0f;
    else if (c <= -1.0f)
        c = -1.0f;
    return Angle_ToDeg(asinf(-c));
}

void Angle_InitGlobal(void)
{
    D_08A29A58 = 180.0f;
}

float Angle_GetLength(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

void Angle_InitGlobalAxis(void)
{
    float new_var;
    new_var = -1.0f;
    D_08B6C478.x = 0.0f;
    D_08B6C478.y = 0.0f;
    D_08B6C478.z = new_var;
    __record_needed_destruction(D_08A29A60);
}

float Angle_AbsDiffRad(float arg0, float arg1)
{
    float temp_f0;
    float temp_f14;
    float temp_f15;
    float new_var[2];
    float var_f16;
    temp_f15 = (arg0 + 3.1415927f) - (arg1 + 3.1415927f);
    temp_f14 = temp_f15 + 6.2831855f;
    new_var[0] = temp_f15;
    temp_f0 = temp_f15 - 6.2831855f;
    if (new_var[0] < 0.0f) {
        new_var[0] = -temp_f15;
    }
    var_f16 = temp_f14;
    if (var_f16 < 0.0f) {
        var_f16 = -temp_f14;
    }
    new_var[1] = temp_f0;
    if (new_var[1] < 0.0f) {
        new_var[1] = -temp_f0;
    }
    if ((!(new_var[0] < var_f16)) || (!(new_var[0] < new_var[1]))) {
        if (var_f16 < new_var[1]) {
            return temp_f14;
        }
        return temp_f0;
    }
    return temp_f15;
}
