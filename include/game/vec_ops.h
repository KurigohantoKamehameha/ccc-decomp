#ifndef GAME_VEC_OPS_H
#define GAME_VEC_OPS_H

#include "game/vec_copy.h"

extern "C" {
void Vfpu_Vec3Add(void *out, const void *a, const void *b);
void Vfpu_Vec3Sub(void *out, const void *a, const void *b);
void Vfpu_Vec3Scale(void *out, const void *v, float scale);
void Vfpu_Vec3Normalize(void *out, const void *v);
float Vfpu_Sqrtf(float value);
}

#define VEC3_OPS(T) \
    inline void Copy(T &out, const T &v) { out.x = v.x; out.y = v.y; out.z = v.z; } \
    inline void Add(T &out, const T &a, const T &b) { const T *p = &b; T r; Vfpu_Vec3Add(&r, &a, p); Copy(out, r); } \
    inline void Sub(T &out, const T &a, const T &b) { T r; Vfpu_Vec3Sub(&r, &a, &b); Copy(out, r); } \
    inline void Scale(T &out, const T &v, float scale) { T r; Vfpu_Vec3Scale(&r, &v, scale); Copy(out, r); } \
    inline void Normalize(T &out, const T &v) { T r; Vfpu_Vec3Normalize(&r, &v); Copy(out, r); } \
    inline float Length(const T &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); } \
    inline T operator+(const T &a, const T &b) { T out; T r; Vfpu_Vec3Add(&r, &a, &b); Copy(out, r); return out; } \
    inline T operator-(const T &a, const T &b) { T out; T r; Vfpu_Vec3Sub(&r, &a, &b); Copy(out, r); return out; } \
    inline T operator*(const T &v, float scale) { T out; T r; const T *p = &v; Vfpu_Vec3Scale(&r, p, scale); Copy(out, r); return out; } \
    inline void operator+=(T &a, const T &b) { T sum; T *p = &sum; Add(sum, a, b); a = sum; } \
    inline void operator*=(T &v, float scale) { T scaled; T *p = &scaled; Scale(scaled, v, scale); v = scaled; }

VEC3_OPS(Pos3W)
VEC3_OPS(Vec3WA)
VEC3_OPS(Vec3A)

#endif
