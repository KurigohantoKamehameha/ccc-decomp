#include "game/vec.h"

void func_08998A6C(struct Vec4 *, struct Vec4 *); void func_08999998(struct Vec4 *, struct Vec4 *, float); void func_08999854(struct Mat4 *, struct Vec4 *);
struct Mat4 *Mat4_FromAxisAngle(struct Mat4 *out, int unused, struct Vec4 *q, float a){ struct Vec4 t = *q; struct Vec4 u, w; struct Mat4 m; func_08998A6C(&u, &t); func_08999998(&w, &u, a); func_08999854(&m, &w); *out = m; return out; }
