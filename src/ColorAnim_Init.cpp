#include "game/value_anims.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/random_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

static inline float Clamp(float x)
{
    return x > 1.0f ? 1.0f : x < 0.0f ? 0.0f : x;
}

void ColorAnim_Init(ColorKeyAnim *colorKeyAnim, void *t)
{
    float r, g, b, a;
    ColorKey *k;
    KeyAnim_Clear((KeyAnim *)colorKeyAnim);
    r = ColorKeys_GetRandomR((char *)t);
    g = ColorKeys_GetRandomG(t);
    b = ColorKeys_GetRandomB((char *)t);
    a = ColorKeys_GetRandomA(t);
    r = Clamp(r);
    g = Clamp(g);
    b = Clamp(b);
    a = Clamp(a);
    if (t) {
        k = (ColorKey *)KeyAnim_GetKey((int)t, 0x10, 0);
        if (ColorKeys_GetRandomR((char *)t) != 0.0f || ColorKeys_GetRandomG(t) != 0.0f || ColorKeys_GetRandomB((char *)t) != 0.0f ||
            ColorKeys_GetRandomA(t) != 0.0f) {
            if (ColorKeys_GetRandomR((char *)t) != 0.0f && ColorKeys_GetRandomG(t) < 0.0f && ColorKeys_GetRandomB((char *)t) < 0.0f) {
                colorKeyAnim->r = colorKeyAnim->g = colorKeyAnim->b = 1.0f - Random_FloatHalf() * r;
            } else {
                colorKeyAnim->r = 1.0f - Random_FloatHalf() * r;
                colorKeyAnim->g = 1.0f - Random_FloatHalf() * g;
                colorKeyAnim->b = 1.0f - Random_FloatHalf() * b;
            }
            colorKeyAnim->a = 1.0f - Random_FloatHalf() * a;
            colorKeyAnim->flags |= 8;
        } else {
            colorKeyAnim->r = colorKeyAnim->g = colorKeyAnim->b = colorKeyAnim->a = 1.0f;
        }
        colorKeyAnim->red = k->r;
        colorKeyAnim->green = k->g;
        colorKeyAnim->blue = k->b;
        colorKeyAnim->alpha = k->a;
        KeyAnim_CheckKeys((KeyAnim *)colorKeyAnim, (int)t, 0x10);
    }
}
#ifdef __cplusplus
}
#endif
