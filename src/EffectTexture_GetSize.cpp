#include "game/effect_texture.h"
#include "game/effect_texture_funcs.h"

struct S2;
struct S3;

struct S2 {
    int value;
};

struct S3 {
    int value;
};

void EffectTexture_GetSize(EffectTexture *effectTexture, int *p1, int *p2)
{
    if (effectTexture == 0) {
        return;
    }
    if (((S2 *)p1) == 0) {
        return;
    }
    if (((S3 *)p2) == 0) {
        return;
    }
    ((S2 *)p1)->value = effectTexture->width;
    ((S3 *)p2)->value = effectTexture->height;
    return;
}
