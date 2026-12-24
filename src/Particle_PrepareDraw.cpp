#include "game/color.h"
struct Particle;

union Color {
    int value;
    unsigned char c[4];
};
struct Mat;
struct V4;

struct Sub {
    char pad00[0x40];
    Rgba color;
    float radius;
};

struct Obj {
    char pad00[0x140];
    char colorAnim[0x64];
    int model;
    char pad1A8[0x95];
    unsigned char b0 : 3, visible : 1, hidden : 1, b5 : 3;
    short node;
};

struct Ctx {
    char pad00[8];
    int mode;
    char pad0C[0x18];
    int forceVisible;
    V4 *color;
};

extern Ctx g_EffectRenderContext;
extern "C" {
Sub *ParticlePool_GetMatrix(int);
int ColorAnim_GetColor(Mat *, V4 *);
float Particle_BuildMatrix(Obj *, Sub *, int);
void EffectModel_SetVisible(int, int);

void Particle_PrepareDraw(Particle *particle)
{
    Sub *s = 0;
    s = ParticlePool_GetMatrix(((Obj *)particle)->node);
    Color c;
    signed char x, y, z;
    c.value = ColorAnim_GetColor((Mat *)((Obj *)particle)->colorAnim, g_EffectRenderContext.color);
    signed char *d = 0;
    d = (signed char *)&s->color;
    x = c.c[0];
    y = c.c[1];
    z = c.c[2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
    x = c.c[3];
    d[3] = x;
    ((Obj *)particle)->visible = s->color.a != 0;
    if (g_EffectRenderContext.forceVisible || ((Obj *)particle)->visible)
        s->radius = Particle_BuildMatrix((Obj *)particle, s, 0);
    if (g_EffectRenderContext.mode == 2 && ((Obj *)particle)->model) {
        if (!((Obj *)particle)->hidden)
            EffectModel_SetVisible(((Obj *)particle)->model, ((Obj *)particle)->visible);
        else
            EffectModel_SetVisible(((Obj *)particle)->model, 0);
    }
}
}
