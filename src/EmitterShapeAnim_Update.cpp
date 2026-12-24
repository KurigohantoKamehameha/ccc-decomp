#include "game/key_anim.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/effect_globals.h"

extern "C" {

void EmitterShapeAnim_Update(ShapeKeyAnim *shapeKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)shapeKeyAnim, (void *)k, 0x20, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)shapeKeyAnim, (void *)k, 0x20);
    if (f == 0.0f)
        return;
    EmitterShapeAnim_Interpolate(shapeKeyAnim, ((char *)&shapeKeyAnim->size), ((char *)&shapeKeyAnim->rotation), (void *)k, 0x20, e, f);
}
}
