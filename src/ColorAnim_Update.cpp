#include "game/value_anims.h"
#include "game/color_anim_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"

extern "C" {
typedef struct Obj {
    char pad00[0x20];
    unsigned char r, g, b, a;
} Obj;

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline unsigned char ToByte(float v)
{
    return v < 0.0f ? 0 : (v > 255.0f ? 255 : (int)v);
}

static inline void SetColor(Obj *s, float r, float g, float b, float a)
{
    s->r = ToByte(r);
    s->g = ToByte(g);
    s->b = ToByte(b);
    s->a = ToByte(a);
}

void ColorAnim_Update(void *s, int frame)
{
    ColorKey *k = (ColorKey *)KeyAnim_Advance((KeyAnim *)((Obj *)s), (void *)frame, 0x10, g_ParticleStep);
    float t;
    unsigned char r, g, b, a;
    if (!k)
        return;
    t = KeyAnim_GetRatio((KeyAnim *)((Obj *)s), (void *)frame, 0x10);
    if (t == 0.0f)
        return;
    ((Obj *)s)->r = (int)Lerp(k[0].r, k[1].r, t);
    ((Obj *)s)->g = (int)Lerp(k[0].g, k[1].g, t);
    ((Obj *)s)->b = (int)Lerp(k[0].b, k[1].b, t);
    ((Obj *)s)->a = (int)Lerp(k[0].a, k[1].a, t);
    r = ((Obj *)s)->r;
    g = ((Obj *)s)->g;
    b = ((Obj *)s)->b;
    a = ((Obj *)s)->a;
    SetColor((Obj *)s, r, g, b, a);
}
}
