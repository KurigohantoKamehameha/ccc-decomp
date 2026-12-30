#include "game/vec_copy.h"
#include "game/math_funcs.h"
#include "game/random_funcs.h"
#include "game/random_globals.h"
#include "game/rng.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern unsigned int g_RandomSeed;
extern unsigned int g_RandomTwist[2];
}

int Random_Range(int unused, int low, int high)
{
    int base = low;
    int span = high - low;
    Rng rng;
    int count = span + 1;
    return base + rng.Next() % count;
}

void Random_ShuffleInts(int *values, int count)
{
    Rng random;
    int index = 0;
    if (index < count) {
        do {
            int j = random.Next() % count;
            int original = values[index];
            int other = values[j];
            values[j] = original;
            values[index] = other;
            ++index;
        } while (index < count);
    }
}

void Random_VecInBox(void *out, Vec3 *size)
{
    Random_VecHalf((Vec3 *)out);
    Vfpu_Vec3Mul((Vec3 *)out, (const Vec3 *)out, size);
}

void Random_VecOnSphere(Mat4A *matrix, float x0)
{
    Random_VecHalf((Vec3 *)matrix);
    Vfpu_Vec3Normalize(matrix, matrix);
    Vfpu_Vec3Scale(matrix, matrix, x0);
}

void Random_VecInSphere(Vec3 *out, float *size)
{
    float radius = ((Pos2 *)size)->x;
    float diameter = radius * 2.0f;
    Vec3 box;
    float radiusSq;
    box.z = diameter;
    box.y = diameter;
    box.x = diameter;
    radiusSq = radius * radius;
    do {
        Random_VecInBox(out, &box);
    } while (Vec3_LengthSq(out) > radiusSq);
    out->y = Random_Float01() * ((Pos2 *)size)->y;
}

void Random_VecOnCircle(Vec3 *out, float *len)
{
    float r = Math_DegToRad(Random_Float01() * 360.0f);
    out->x = Vfpu_Cosf(r) * *len;
    out->y = 0.0f;
    out->z = Vfpu_Sinf(r) * *len;
}

void Random_Init(void)
{
    Random_Seed(0);
}

void Random_Seed(int seed)
{
    unsigned int s = seed;
    if (!s)
        s = g_RandomSeed + 0x1571;
    g_RandomSeed = s;
    g_RandomState[0] = s;
    for (g_RandomIndex = 1; g_RandomIndex < 624; g_RandomIndex++)
        g_RandomState[g_RandomIndex] =
            1812433253 * (g_RandomState[g_RandomIndex - 1] ^ (g_RandomState[g_RandomIndex - 1] >> 30)) + g_RandomIndex;
}

unsigned int Random_Next(void)
{
    unsigned int y;
    if (g_RandomIndex >= 624) {
        int k;
        if (g_RandomIndex == 625)
            Random_Seed(0);
        for (k = 0; k < 227; k++) {
            y = (g_RandomState[k] & 0x80000000) | (g_RandomState[k + 1] & 0x7FFFFFFF);
            g_RandomState[k] = g_RandomState[k + 397] ^ (y >> 1) ^ g_RandomTwist[y & 1];
        }
        for (; k < 623; k++) {
            y = (g_RandomState[k] & 0x80000000) | (g_RandomState[k + 1] & 0x7FFFFFFF);
            g_RandomState[k] = g_RandomState[k - 227] ^ (y >> 1) ^ g_RandomTwist[y & 1];
        }
        y = (g_RandomState[623] & 0x80000000) | (g_RandomState[0] & 0x7FFFFFFF);
        g_RandomState[623] = g_RandomState[396] ^ (y >> 1) ^ g_RandomTwist[y & 1];
        g_RandomIndex = 0;
    }
    y = g_RandomState[g_RandomIndex];
    g_RandomIndex = g_RandomIndex + 1;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= y >> 18;
    return y;
}

float Random_Float01(void)
{
    return (float)Random_Next() * 2.3283064e-10f;
}

float Random_FloatSigned(void)
{
    return (float)Random_Next() * 4.656613e-10f - 1.0f;
}

float Random_FloatHalf(void)
{
    return (float)Random_Next() * 2.3283064e-10f - 0.5f;
}

float Random_Sign(void)
{
    int r0 = Random_Next();
    if (!((r0 & 0x1) == 0)) {
        return 1.0f;
    }
    return -1.0f;
}

void *Random_VecHalf(Vec3 *vector)
{
    vector->x = Random_FloatHalf();
    vector->y = Random_FloatHalf();
    vector->z = Random_FloatHalf();
    return vector;
}
