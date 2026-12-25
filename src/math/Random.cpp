#include "game/math_funcs.h"
#include "game/random_funcs.h"
#include "game/random_globals.h"
#include "game/rng.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern unsigned int D_08A2A3A0;
extern unsigned int D_08A2A3A4[2];
}

inline int Roll(int lo, int n)
{
    Rng r;
    int m = n + 1;
    return lo + r.Next() % m;
}

int Random_Range(int a, int lo, int hi)
{
    int base = lo;
    int n = hi - lo;
    Rng r;
    int m = n + 1;
    return base + r.Next() % m;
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

void Random_VecInBox(void *p0, Vec3 *p1)
{
    Random_VecHalf(p0);
    Vfpu_Vec3Mul((Vec3 *)p0, (const Vec3 *)p0, p1);
}

void Random_VecOnSphere(Mat4A *p0, float x0)
{
    Random_VecHalf(p0);
    Vfpu_Vec3Normalize(p0, p0);
    Vfpu_Vec3Scale(p0, p0, x0);
}

typedef struct RandBox {
    float radius;
    float height;
} RandBox;

void Random_VecInSphere(Vec3 *out, float *in)
{
    float r = ((RandBox *)in)->radius;
    float d = r * 2.0f;
    Vec3 box;
    float r2;
    box.z = d;
    box.y = d;
    box.x = d;
    r2 = r * r;
    do {
        Random_VecInBox(out, &box);
    } while (Vec3_LengthSq(out) > r2);
    out->y = Random_Float01() * ((RandBox *)in)->height;
}

void Random_VecOnCircle(Vec3 *out, float *len)
{
    float r = Math_DegToRad(Random_Float01() * 360.0f);
    out->x = Vfpu_Cosf(r) * *len;
    out->y = 0.0f;
    out->z = Vfpu_Sinf(r) * *len;
}

extern void Random_Init(void)
{
    Random_Seed(0);
}

void Random_Seed(int seed)
{
    unsigned int s = seed;
    if (!s)
        s = D_08A2A3A0 + 0x1571;
    D_08A2A3A0 = s;
    D_08AEFEE4[0] = s;
    for (D_08AF08A4 = 1; D_08AF08A4 < 624; D_08AF08A4++)
        D_08AEFEE4[D_08AF08A4] =
            1812433253 * (D_08AEFEE4[D_08AF08A4 - 1] ^ (D_08AEFEE4[D_08AF08A4 - 1] >> 30)) + D_08AF08A4;
}

unsigned int Random_Next(void)
{
    unsigned int y;
    if (D_08AF08A4 >= 624) {
        int k;
        if (D_08AF08A4 == 625)
            Random_Seed(0);
        for (k = 0; k < 227; k++) {
            y = (D_08AEFEE4[k] & 0x80000000) | (D_08AEFEE4[k + 1] & 0x7FFFFFFF);
            D_08AEFEE4[k] = D_08AEFEE4[k + 397] ^ (y >> 1) ^ D_08A2A3A4[y & 1];
        }
        for (; k < 623; k++) {
            y = (D_08AEFEE4[k] & 0x80000000) | (D_08AEFEE4[k + 1] & 0x7FFFFFFF);
            D_08AEFEE4[k] = D_08AEFEE4[k - 227] ^ (y >> 1) ^ D_08A2A3A4[y & 1];
        }
        y = (D_08AEFEE4[623] & 0x80000000) | (D_08AEFEE4[0] & 0x7FFFFFFF);
        D_08AEFEE4[623] = D_08AEFEE4[396] ^ (y >> 1) ^ D_08A2A3A4[y & 1];
        D_08AF08A4 = 0;
    }
    y = D_08AEFEE4[D_08AF08A4];
    D_08AF08A4 = D_08AF08A4 + 1;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= y >> 18;
    return y;
}

float Random_Float01(void)
{
    float var_f12;
    int temp_v0;

    temp_v0 = Random_Next();
    var_f12 = (float)temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return var_f12 * 2.3283064e-10f;
}

float Random_FloatSigned(void)
{
    float var_f12;
    int temp_v0;

    temp_v0 = Random_Next();
    var_f12 = (float)temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return (var_f12 * 4.656613e-10f) - 1.0f;
}

float Random_FloatHalf(void)
{
    float var_f12;
    int temp_v0;

    temp_v0 = Random_Next();
    var_f12 = (float)temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return (var_f12 * 2.3283064e-10f) - 0.5f;
}

float Random_Sign(void)
{
    int r0 = Random_Next();
    if (!((r0 & 0x1) == 0)) {
        return 1.0f;
    }
    return -1.0f;
}

void *Random_VecHalf(void *arg0)
{
    (*(float *)((char *)arg0 + 0)) = Random_FloatHalf();
    (*(float *)((char *)arg0 + 4)) = Random_FloatHalf();
    (*(float *)((char *)arg0 + 8)) = Random_FloatHalf();
    return arg0;
}
