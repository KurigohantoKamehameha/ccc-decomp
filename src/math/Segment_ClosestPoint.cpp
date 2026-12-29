#include "game/vec.h"
#include "game/segment_funcs.h"
#include "game/vfpu_funcs.h"

typedef struct Vec3A Vec3A;
typedef struct Vec3WA Vec3WA;

static inline float Clamp(const float *v, const float *lo, const float *hi)
{
    float r;
    r = *v < *lo ? *lo : (*hi < *v ? *hi : *v);
    return r;
}
#ifdef __cplusplus
extern "C" {
#endif

static inline void Sub(Vec3WA *o, const Vec3WA *a, const Vec3WA *b, Vec3WA *s)
{
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Sub(&w, a, b);
    s->x = w.x;
    s->y = w.y;
    s->z = w.z;
    *o = *s;
}

static inline void Add(Vec3WA *o, const Vec3WA *a, const Vec3WA *b, Vec3WA *s)
{
    Vec3WA w;
    Vec3WA *pw = &w;
    Vfpu_Vec3Add(&w, a, b);
    s->x = w.x;
    s->y = w.y;
    s->z = w.z;
    *o = *s;
}

static inline void Scale(Vec3WA *o, const Vec3WA *a, float k)
{
    Vec3WA w;
    Vfpu_Vec3Scale(&w, a, k);
    o->x = w.x;
    o->y = w.y;
    o->z = w.z;
}

int Segment_ClosestPoint(Vec3WA *out, const Vec3WA *from, const Vec3WA *to, const Vec3WA *position)
{
    Vec3WA s;
    float m, lo, hi;
    Vec3WA u;
    Vec3WA d;
    Vec3WA q;
    Vec3WA g;
    Vec3WA *ps = &s, *pg = &g;
    float k, l;
    Sub(&d, position, from, &s);
    Sub(&q, to, from, &s);
    k = Vfpu_Vec3Dot(&d, &q);
    l = Vfpu_Vec3Dot(&q, &q);
    if (l == 0.0f)
        return 0;
    m = k / l;
    lo = 0.0f;
    hi = 1.0f;
    k = Clamp(&m, &lo, &hi);
    Scale(&u, &q, k);
    {
        const Vec3WA *pu = &u;
        Add(&d, from, pu, &s);
    }
    Sub(&q, &d, position, &s);
    out->x = d.x;
    out->y = d.y;
    out->z = d.z;
    return 1;
}
#ifdef __cplusplus
}
#endif
