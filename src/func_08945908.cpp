#ifdef __cplusplus
extern "C" {
#endif
typedef struct Pal { char p0[8]; unsigned short r, g, b, a; } Pal;
typedef struct Obj { int f0; signed char flags; char p5[0xB]; float r, g, b, a; unsigned char cr, cg, cb, ca; } Obj;
void func_089441E8(Obj *);
float func_08956188(void *);
float func_08956190(void *);
float func_08956198(void *);
float func_089561A0(void *);
Pal *func_089441FC(void *, int, int);
float func_08946CBC(void);
void func_08944210(Obj *, void *, int);
static inline float Clamp(float x) { return x > 1.0f ? 1.0f : x < 0.0f ? 0.0f : x; }
void func_08945908(Obj *o, void *t) {
    float r, g, b, a;
    Pal *k;
    func_089441E8(o);
    r = func_08956188(t);
    g = func_08956190(t);
    b = func_08956198(t);
    a = func_089561A0(t);
    r = Clamp(r); g = Clamp(g); b = Clamp(b); a = Clamp(a);
    if (t) {
        k = func_089441FC(t, 0x10, 0);
        if (func_08956188(t) != 0.0f || func_08956190(t) != 0.0f || func_08956198(t) != 0.0f || func_089561A0(t) != 0.0f) {
            if (func_08956188(t) != 0.0f && func_08956190(t) < 0.0f && func_08956198(t) < 0.0f) {
                o->r = o->g = o->b = 1.0f - func_08946CBC() * r;
            } else {
                o->r = 1.0f - func_08946CBC() * r;
                o->g = 1.0f - func_08946CBC() * g;
                o->b = 1.0f - func_08946CBC() * b;
            }
            o->a = 1.0f - func_08946CBC() * a; o->flags |= 8;
        } else {
            o->r = o->g = o->b = o->a = 1.0f;
        }
        o->cr = k->r; o->cg = k->g; o->cb = k->b; o->ca = k->a;
        func_08944210(o, t, 0x10);
    }
}
#ifdef __cplusplus
}
#endif
