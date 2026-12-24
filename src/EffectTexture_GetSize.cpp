#include "game/effect_texture.h"

struct S2;
struct S3;

struct S2 {
    int value;
};

struct S3 {
    int value;
};

extern "C" void EffectTexture_GetSize(EffectTexture *p0, S2 *p1, S3 *p2)
{
    if (p0 == 0) {
        return;
    }
    if (p1 == 0) {
        return;
    }
    if (p2 == 0) {
        return;
    }
    p1->value = p0->width;
    p2->value = p0->height;
    return;
}
