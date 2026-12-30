#include "game/unsized.h"
#include "game/angle.h"
#include "game/angle_funcs.h"
#include "game/angle_globals.h"
#include "game/libc_funcs.h"
#include "game/vec.h"

extern "C" {
extern float func_089896DC(float, float);
extern struct Vec3 g_AngleAxis;
extern char g_AngleAxisDtorNode[UNSIZED];
extern void __record_needed_destruction(void *);
}

float Angle_ToRad(float degrees)
{
    return degrees * DEG_TO_RAD;
}

float Angle_ToDeg(float radians)
{
    return radians * RAD_TO_DEG;
}

float Angle_Wrap360(float degrees)
{
    if (degrees >= 0.0f && degrees < 360.0f)
        return degrees;
    float wrapped = (float)fmod((double)degrees, 360.0);
    if (wrapped < 0.0f)
        wrapped += 360.0f;
    else if (wrapped > 360.0f)
        wrapped -= 360.0f;
    return wrapped;
}

float Angle_FromXZ(float x, float y, float z)
{
    return Angle_ToDeg(func_089896DC(x, z));
}

float Angle_GetPitch(float x, float y, float z)
{
    float length = Angle_GetLength(x, y, z);
    if (length == 0.0f)
        return 0.0f;
    float sine = y / length;
    if (sine >= 1.0f)
        sine = 1.0f;
    else if (sine <= -1.0f)
        sine = -1.0f;
    return Angle_ToDeg(asinf(-sine));
}

void Angle_InitGlobal(void)
{
    AngleHalfCircle = 180.0f;
}

float Angle_GetLength(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

void Angle_InitGlobalAxis(void)
{
    float z = -1.0f;
    g_AngleAxis.x = 0.0f;
    g_AngleAxis.y = 0.0f;
    g_AngleAxis.z = z;
    __record_needed_destruction(g_AngleAxisDtorNode);
}

float Angle_AbsDiffRad(float a, float b)
{
    float difference = (a + 3.1415927f) - (b + 3.1415927f);
    float above = difference + 6.2831855f;
    float below = difference - 6.2831855f;
    float size = difference < 0.0f ? -difference : difference;
    float sizeAbove = above < 0.0f ? -above : above;
    float sizeBelow = below < 0.0f ? -below : below;
    if (size < sizeAbove && size < sizeBelow)
        return difference;
    if (sizeAbove < sizeBelow)
        return above;
    return below;
}

unsigned char Angle_IsNear(float a, float b, float tolerance)
{
    float difference = Angle_AbsDiff(a, b);
    return difference <= tolerance;
}

unsigned char Angle_IsFar(float a, float b, float tolerance)
{
    return !Angle_IsNear(a, b, tolerance);
}

Vec3 Angle_RotateY(const Vec3 *vector, float degrees)
{
    Vec3 rotated;
    float angle = Angle_ToRad(degrees);
    rotated.x = vector->x * cosf(angle) + vector->z * sinf(angle);
    rotated.y = vector->y;
    rotated.z = vector->z * cosf(angle) - vector->x * sinf(angle);
    return rotated;
}
