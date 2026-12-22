struct __attribute__((aligned(16))) Vec { float x, y, z; };
typedef struct Vec Vec;
struct __attribute__((aligned(16))) VecW { float x, y, z; int w; };
typedef struct VecW VecW;
static inline float ClampP(const float *v, const float *lo, const float *hi) { float r; r = *v < *lo ? *lo : (*hi < *v ? *hi : *v); return r; }
#ifdef __cplusplus
extern "C" {
#endif
void Vfpu_Vec3Sub(void *, const void *, const void *);
float func_08998954(const void *, const void *);
void Vfpu_Vec3Scale(void *, const void *, float);
void Vfpu_Vec3Add(void *, const void *, const void *);
static inline void Sub(VecW *o, const VecW *a, const VecW *b, VecW *s) { VecW w; VecW *pw = &w; Vfpu_Vec3Sub(&w, a, b); s->x = w.x; s->y = w.y; s->z = w.z; *o = *s; }
static inline void Add(VecW *o, const VecW *a, const VecW *b, VecW *s) { VecW w; VecW *pw = &w; Vfpu_Vec3Add(&w, a, b); s->x = w.x; s->y = w.y; s->z = w.z; *o = *s; }
static inline void Scale(VecW *o, const VecW *a, float k) { VecW w; Vfpu_Vec3Scale(&w, a, k); o->x = w.x; o->y = w.y; o->z = w.z; }
float Vfpu_Sqrtf(float);
typedef struct Hit { float x, y, z, w; } Hit;
int func_088F4668(Hit *out, const VecW *a, const VecW *b, const VecW *p, float r0, float r1) {
    VecW s; float m, lo, hi; VecW u; VecW d; VecW q; VecW g; VecW *ps = &s, *pg = &g; float k, l, r;
    Sub(&d, p, a, &s);
    Sub(&q, b, a, &s);
    k = func_08998954(&d, &q);
    l = func_08998954(&q, &q);
    if (l == 0.0f) return 0;
    m = k / l; lo = 0.0f; hi = 1.0f; r = r0 + r1; k = ClampP(&m, &lo, &hi);
    Scale(&u, &q, k);
    { const VecW *pu = &u; Add(&d, a, pu, &s); }
    Sub(&q, &d, p, &s);
    l = Vfpu_Sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
    if (l <= r) {
        out->x = d.x;
        out->y = d.y;
        out->z = d.z;
        out->w = r - l;
        return 1;
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
