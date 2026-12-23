union Color { int value; unsigned char c[4]; };
struct Rgba { unsigned char r, g, b, a; };
struct Mat;
struct V4;
struct Sub { char pad00[0x40]; Rgba col; float f44; };
struct Obj { char pad00[0x140]; char f140[0x64]; int f1A4; char pad1A8[0x95]; unsigned char b0 : 3, vis : 1, hide : 1, b5 : 3; short id; };
struct Ctx { char pad00[8]; int mode; char pad0C[0x18]; int f24; V4 *f28; };
extern Ctx g_EffectRenderContext;
extern "C" {
Sub *ParticlePool_GetMatrix(int);
int ColorAnim_GetColor(Mat *, V4 *);
float Particle_BuildMatrix(Obj *, Sub *, int);
void EffectModel_SetVisible(int, int);
void Particle_PrepareDraw(Obj *o) {
    Sub *s = 0;
    s = ParticlePool_GetMatrix(o->id);
    Color c;
    signed char x, y, z;
    c.value = ColorAnim_GetColor((Mat *)o->f140, g_EffectRenderContext.f28);
    signed char *d = 0;
    d = (signed char *)&s->col;
    x = c.c[0];
    y = c.c[1];
    z = c.c[2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
    x = c.c[3];
    d[3] = x;
    o->vis = s->col.a != 0;
    if (g_EffectRenderContext.f24 || o->vis) s->f44 = Particle_BuildMatrix(o, s, 0);
    if (g_EffectRenderContext.mode == 2 && o->f1A4) {
        if (!o->hide) EffectModel_SetVisible(o->f1A4, o->vis);
        else EffectModel_SetVisible(o->f1A4, 0);
    }
}
}
