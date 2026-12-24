#include "game/value_anims.h"

#ifdef __cplusplus
extern "C" {
#endif

void KeyAnim_Clear(ColorKeyAnim *);
float ColorKeys_GetRandomR(void *);
float ColorKeys_GetRandomG(void *);
float ColorKeys_GetRandomB(void *);
float ColorKeys_GetRandomA(void *);
ColorKey *KeyAnim_GetKey(void *, int, int);
float Random_FloatHalf(void);
void KeyAnim_CheckKeys(ColorKeyAnim *, void *, int);

static inline float Clamp(float x)
{
    return x > 1.0f ? 1.0f : x < 0.0f ? 0.0f : x;
}

void ColorAnim_Init(ColorKeyAnim *o, void *t)
{
    float r, g, b, a;
    ColorKey *k;
    KeyAnim_Clear(o);
    r = ColorKeys_GetRandomR(t);
    g = ColorKeys_GetRandomG(t);
    b = ColorKeys_GetRandomB(t);
    a = ColorKeys_GetRandomA(t);
    r = Clamp(r);
    g = Clamp(g);
    b = Clamp(b);
    a = Clamp(a);
    if (t) {
        k = KeyAnim_GetKey(t, 0x10, 0);
        if (ColorKeys_GetRandomR(t) != 0.0f || ColorKeys_GetRandomG(t) != 0.0f || ColorKeys_GetRandomB(t) != 0.0f ||
            ColorKeys_GetRandomA(t) != 0.0f) {
            if (ColorKeys_GetRandomR(t) != 0.0f && ColorKeys_GetRandomG(t) < 0.0f && ColorKeys_GetRandomB(t) < 0.0f) {
                o->r = o->g = o->b = 1.0f - Random_FloatHalf() * r;
            } else {
                o->r = 1.0f - Random_FloatHalf() * r;
                o->g = 1.0f - Random_FloatHalf() * g;
                o->b = 1.0f - Random_FloatHalf() * b;
            }
            o->a = 1.0f - Random_FloatHalf() * a;
            o->flags |= 8;
        } else {
            o->r = o->g = o->b = o->a = 1.0f;
        }
        o->red = k->r;
        o->green = k->g;
        o->blue = k->b;
        o->alpha = k->a;
        KeyAnim_CheckKeys(o, t, 0x10);
    }
}
#ifdef __cplusplus
}
#endif
