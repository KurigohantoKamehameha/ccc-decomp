#include "game/mob.h"
#include "game/color.h"
#include "game/effect_model_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_render_globals.h"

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

extern "C" {
int ColorAnim_GetColor(Mat *, V4 *);

void Particle_PrepareDraw(Particle *particle)
{
    Sub *matrix = 0;
    matrix = (Sub *)ParticlePool_GetMatrix(((Obj *)particle)->node);
    LayoutColor color;
    signed char x, y, z;
    color.word = ColorAnim_GetColor((Mat *)((Obj *)particle)->colorAnim, (V4 *)g_EffectRenderContext.color);
    signed char *dst = 0;
    dst = (signed char *)&matrix->color;
    x = color.rgba[0];
    y = color.rgba[1];
    z = color.rgba[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    x = color.rgba[3];
    dst[3] = x;
    ((Obj *)particle)->visible = matrix->color.a != 0;
    if (g_EffectRenderContext.forceVisible || ((Obj *)particle)->visible)
        matrix->radius = Particle_BuildMatrix((Particle *)((Obj *)particle), (Mat44A *)matrix, 0);
    if (g_EffectRenderContext.mode == 2 && ((Obj *)particle)->model) {
        if (!((Obj *)particle)->hidden)
            EffectModel_SetVisible((EffectModel *)(((Obj *)particle)->model), ((Obj *)particle)->visible);
        else
            EffectModel_SetVisible((EffectModel *)(((Obj *)particle)->model), 0);
    }
}
}
