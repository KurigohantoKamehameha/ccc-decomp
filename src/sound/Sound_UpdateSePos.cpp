#include "game/vec.h"
#include "game/sound.h"
#include "game/libc_funcs.h"
#include "game/sound_funcs.h"
#include "game/vfpu_funcs.h"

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

void Sound_UpdateSePos(Sound *sound, int handle, const Vec3 *pos, float near, float far, float volNear, float volFar)
{
    if (!handle)
        return;
    Vec4A localDir;
    Vec4A in;
    Vec4A *pin = &in;
    Mat44A listener;
    Set(in, pos->x, pos->y, pos->z, 1.0f);
    memcpy(&listener, &sound->listenerMatrix, sizeof(listener));
    Vfpu_Mat4TransformVec4(&localDir, &listener, pin);
    localDir.w = 0.0f;
    float dist = Vfpu_Sqrtf(localDir.x * localDir.x + localDir.y * localDir.y + localDir.z * localDir.z);
    float clampedDist = Clamp(dist, near, far);
    dist = Min(dist, far);
    float volume = far == near ? volNear : (clampedDist - near) / (far - near) * (volFar - volNear) + volNear;
    localDir.y = 0.0f;
    localDir = Normalize(localDir);
    volume *= 127.0f;
    if (localDir.z < 0.0f)
        volume *= (localDir.z + 1.0f) * 0.5f + 0.5f;
    float pan = 64.0f;
    if (localDir.x != 0.0f) {
        if (localDir.x > 0.0f)
            pan -= dist / far * 64.0f;
        else
            pan += dist / far * 64.0f;
    }
    Sound_SetSeVolume(sound, (void *)handle, (int)volume);
    Sound_SetSePan(sound, handle, (int)pan);
}
