#include "game/key_anim.h"

extern "C" {
extern float g_EffectStep;
void *KeyAnim_Advance(struct ShapeKeyAnim *, int, int, float);
float KeyAnim_GetRatio(struct ShapeKeyAnim *, int, int);
void EmitterShapeAnim_Interpolate(struct ShapeKeyAnim *, void *, void *, int, int, void *, float);

void EmitterShapeAnim_Update(ShapeKeyAnim *shapeKeyAnim, int k)
{
    void *e = KeyAnim_Advance(shapeKeyAnim, k, 0x20, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio(shapeKeyAnim, k, 0x20);
    if (f == 0.0f)
        return;
    EmitterShapeAnim_Interpolate(shapeKeyAnim, ((char *)&shapeKeyAnim->size), ((char *)&shapeKeyAnim->rotation), k, 0x20, e, f);
}
}
