#include "game/vec.h"
#include "game/sound.h"
extern "C" {
void *memcpy(void *, const void *, unsigned);
void Vfpu_Mat4TransformVec4(Vec4A *, const Mat44A *, const Vec4A *);
float Vfpu_Sqrtf(float);
void Vfpu_Vec4Normalize3(Vec4A *, const Vec4A *);
void Sound_SetSeVolume(Sound *, int, int);
void Sound_SetSePan(Sound *, int, int);
}

template <class T> inline T Min(const T &v, const T &hi)
{
    T r = v;
    if (hi < r)
        r = hi;
    return r;
}

template <class T> inline T Clamp(T v, const T &lo, const T &hi)
{
    T r = lo;
    if (r <= v)
        r = Min(v, hi);
    return r;
}

inline Vec4A Normalize(const Vec4A &v)
{
    Vec4A r;
    Vfpu_Vec4Normalize3(&r, &v);
    r.w = 0.0f;
    return r;
}

inline void Set(Vec4A &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

extern "C" void Sound_UpdateSePos(
    Sound *mgr, int h, const Vec3 *pos, float near, float far, float volNear, float volFar)
{
    if (!h)
        return;
    Vec4A d;
    Vec4A in;
    Vec4A *pin = &in;
    Mat44A m;
    Set(in, pos->x, pos->y, pos->z, 1.0f);
    memcpy(&m, &mgr->listenerMatrix, sizeof(m));
    Vfpu_Mat4TransformVec4(&d, &m, pin);
    d.w = 0.0f;
    float dist = Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    float c = Clamp(dist, near, far);
    dist = Min(dist, far);
    float vol = far == near ? volNear : (c - near) / (far - near) * (volFar - volNear) + volNear;
    d.y = 0.0f;
    d = Normalize(d);
    vol *= 127.0f;
    if (d.z < 0.0f)
        vol *= (d.z + 1.0f) * 0.5f + 0.5f;
    float pan = 64.0f;
    if (d.x != 0.0f) {
        if (d.x > 0.0f)
            pan -= dist / far * 64.0f;
        else
            pan += dist / far * 64.0f;
    }
    Sound_SetSeVolume(mgr, h, (int)vol);
    Sound_SetSePan(mgr, h, (int)pan);
}
