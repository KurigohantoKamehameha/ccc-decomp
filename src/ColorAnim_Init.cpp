#ifdef __cplusplus
extern "C" {
#endif
typedef struct Pal { char p0[8]; unsigned short r, g, b, a; } Pal;
typedef struct Obj { int f0; signed char flags; char p5[0xB]; float r, g, b, a; unsigned char cr, cg, cb, ca; } Obj;
void KeyAnim_Clear(Obj *);
float func_08956188(void *);
float func_08956190(void *);
float func_08956198(void *);
float func_089561A0(void *);
Pal *KeyAnim_GetKey(void *, int, int);
float Random_FloatHalf(void);
void KeyAnim_CheckKeys(Obj *, void *, int);
static inline float Clamp(float x) { return x > 1.0f ? 1.0f : x < 0.0f ? 0.0f : x; }
void ColorAnim_Init(Obj *o, void *t) {
    float r, g, b, a;
    Pal *k;
    KeyAnim_Clear(o);
    r = func_08956188(t);
    g = func_08956190(t);
    b = func_08956198(t);
    a = func_089561A0(t);
    r = Clamp(r); g = Clamp(g); b = Clamp(b); a = Clamp(a);
    if (t) {
        k = KeyAnim_GetKey(t, 0x10, 0);
        if (func_08956188(t) != 0.0f || func_08956190(t) != 0.0f || func_08956198(t) != 0.0f || func_089561A0(t) != 0.0f) {
            if (func_08956188(t) != 0.0f && func_08956190(t) < 0.0f && func_08956198(t) < 0.0f) {
                o->r = o->g = o->b = 1.0f - Random_FloatHalf() * r;
            } else {
                o->r = 1.0f - Random_FloatHalf() * r;
                o->g = 1.0f - Random_FloatHalf() * g;
                o->b = 1.0f - Random_FloatHalf() * b;
            }
            o->a = 1.0f - Random_FloatHalf() * a; o->flags |= 8;
        } else {
            o->r = o->g = o->b = o->a = 1.0f;
        }
        o->cr = k->r; o->cg = k->g; o->cb = k->b; o->ca = k->a;
        KeyAnim_CheckKeys(o, t, 0x10);
    }
}
#ifdef __cplusplus
}
#endif
