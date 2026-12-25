#ifndef GAME_VEC_OPS_H
#define GAME_VEC_OPS_H

#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

#define VEC3_COPY(T, R) \
    inline void Copy(T &out, const R &v) { out.x = v.x; out.y = v.y; out.z = v.z; }

// The unused pointers keep their targets in memory, as in the original.
#define VEC3_OPS(T, R) \
    inline void Add(T &out, const T &a, const T &b) { const T *p = &b; R r; Vfpu_Vec3Add(&r, &a, p); Copy(out, r); } \
    inline void Sub(T &out, const T &a, const T &b) { R r; Vfpu_Vec3Sub(&r, &a, &b); Copy(out, r); } \
    inline void Scale(T &out, const T &v, float scale) { R r; Vfpu_Vec3Scale(&r, &v, scale); Copy(out, r); } \
    inline void Normalize(T &out, const T &v) { R r; Vfpu_Vec3Normalize(&r, &v); Copy(out, r); } \
    inline float Length(const T &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); } \
    inline float LengthSquared(const T &v) { return v.x * v.x + v.y * v.y + v.z * v.z; } \
    inline float Dot(const T &a, const T &b) { return a.x * b.x + a.y * b.y + a.z * b.z; } \
    inline T Normalized(const T &v) { T out; R r; Vfpu_Vec3Normalize(&r, &v); Copy(out, r); return out; } \
    inline T operator+(const T &a, const T &b) { T out; R r; Vfpu_Vec3Add(&r, &a, &b); Copy(out, r); return out; } \
    inline T operator-(const T &a, const T &b) { T out; R r; Vfpu_Vec3Sub(&r, &a, &b); Copy(out, r); return out; } \
    inline T operator*(const T &v, float scale) { T out; R r; const T *p = &v; Vfpu_Vec3Scale(&r, p, scale); Copy(out, r); return out; } \
    inline void operator+=(T &a, const T &b) { T sum; T *p = &sum; Add(sum, a, b); a = sum; } \
    inline void operator*=(T &v, float scale) { T scaled; T *p = &scaled; Scale(scaled, v, scale); v = scaled; }

#define VEC3_OPS_PLAIN(T, R) \
    inline void Add(T &out, const T &a, const T &b) { R r; Vfpu_Vec3Add(&r, &a, &b); Copy(out, r); } \
    inline void Sub(T &out, const T &a, const T &b) { R r; Vfpu_Vec3Sub(&r, &a, &b); Copy(out, r); } \
    inline void Scale(T &out, const T &v, float scale) { R r; Vfpu_Vec3Scale(&r, &v, scale); Copy(out, r); } \
    inline void Normalize(T &out, const T &v) { R r; Vfpu_Vec3Normalize(&r, &v); Copy(out, r); } \
    inline float Length(const T &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); } \
    inline float LengthSquared(const T &v) { return v.x * v.x + v.y * v.y + v.z * v.z; } \
    inline float Dot(const T &a, const T &b) { return a.x * b.x + a.y * b.y + a.z * b.z; } \
    inline T Normalized(const T &v) { T out; R r; Vfpu_Vec3Normalize(&r, &v); Copy(out, r); return out; } \
    inline T operator+(const T &a, const T &b) { T out; R r; Vfpu_Vec3Add(&r, &a, &b); Copy(out, r); return out; } \
    inline T operator-(const T &a, const T &b) { T out; R r; Vfpu_Vec3Sub(&r, &a, &b); Copy(out, r); return out; } \
    inline T operator*(const T &v, float scale) { T out; R r; Vfpu_Vec3Scale(&r, &v, scale); Copy(out, r); return out; } \
    inline void operator+=(T &a, const T &b) { T sum; Add(sum, a, b); a = sum; } \
    inline void operator*=(T &v, float scale) { T scaled; Scale(scaled, v, scale); v = scaled; }

// The original has the same helpers with different temporaries; a source picks one set.
namespace vec_ops {
VEC3_COPY(Pos3W, Pos3W)
VEC3_COPY(Vec3WA, Vec3WA)
VEC3_COPY(Vec3A, Vec3A)
VEC3_OPS(Pos3W, Pos3W)
VEC3_OPS(Vec3WA, Vec3WA)
VEC3_OPS(Vec3A, Vec3A)
}

namespace vec_ops_plain {
VEC3_COPY(Pos3W, Pos3W)
VEC3_COPY(Vec3WA, Vec3WA)
VEC3_COPY(Vec3A, Vec3A)
VEC3_OPS_PLAIN(Pos3W, Pos3W)
VEC3_OPS_PLAIN(Vec3WA, Vec3WA)
VEC3_OPS_PLAIN(Vec3A, Vec3A)
}

namespace vec_ops_copy {
VEC3_COPY(Pos3W, Vec3Copy)
VEC3_COPY(Vec3WA, Vec3Copy)
VEC3_COPY(Vec3W, Vec3Copy)
VEC3_COPY(Vec3A, Vec3Copy)
VEC3_OPS_PLAIN(Pos3W, Vec3Copy)
VEC3_OPS_PLAIN(Vec3WA, Vec3Copy)
VEC3_OPS_PLAIN(Vec3W, Vec3Copy)
}

namespace vec_ops_a {
VEC3_COPY(Pos3W, Vec3A)
VEC3_COPY(Vec3WA, Vec3A)
VEC3_COPY(Vec3W, Vec3A)
VEC3_COPY(Vec3Copy, Vec3A)
VEC3_OPS_PLAIN(Pos3W, Vec3A)
VEC3_OPS_PLAIN(Vec3WA, Vec3A)
VEC3_OPS_PLAIN(Vec3W, Vec3A)
}

#endif
