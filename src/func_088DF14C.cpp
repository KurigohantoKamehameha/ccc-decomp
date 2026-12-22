struct __attribute__((aligned(16))) Vec { float x, y, z; int w; };
struct M { char p[0x10]; float x, y, z; };
struct R1 { struct M *m; };
struct O { char p0[0x4C]; struct R1 *r; char p1[0x120]; struct Vec pos; char p2[0x80]; int cur; int total; char p3[8]; struct Vec a; struct Vec b; };
extern "C" void func_088FBC30(struct M *);
static inline void SetPos(struct M *m, struct Vec *v){ if (v) { m->x = v->x; m->y = v->y; m->z = v->z; } func_088FBC30(m); }
template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" void func_088DF14C(struct O *s){
 if (s->total) { if (s->cur != s->total) { struct Vec v; v.x = s->a.x + (s->b.x - s->a.x) / s->total * s->cur; v.y = s->a.y + (s->b.y - s->a.y) / s->total * s->cur; v.z = s->a.z + (s->b.z - s->a.z) / s->total * s->cur; s->pos = v;
 if (s->r && s->r->m) { struct Vec *q = &s->pos; SetPos(s->r->m, q); }; }
 s->cur++; s->cur = Clamp(s->total, 0, s->cur); } }
