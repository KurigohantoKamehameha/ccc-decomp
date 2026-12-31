#include "game/addr.h"
#include "game/effect_globals.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EmitterShapeAnim_Init(ShapeKeyAnim *shapeKeyAnim, int keys)
{
    KeyAnim_Clear((KeyAnim *)shapeKeyAnim);
    if (keys) {
        shapeKeyAnim->size = *(struct Vec3 *)(KeyAnim_GetKey(keys, 0x20, 0) + 8);
        shapeKeyAnim->rotation = *(struct Vec3 *)(KeyAnim_GetKey(keys, 0x20, 0) + 0x14);
        KeyAnim_CheckKeys((KeyAnim *)shapeKeyAnim, keys, 0x20);
    }
}

struct K {
    char pad[3];
    char flags;
    int pad4;
    Vec3 a0;
    Vec3 a1;
    char pad20[8];
    Vec3 b0;
    Vec3 b1;
};

struct E {
    int pad[2];
    Vec3 v0;
    Vec3 v1;
};

void EmitterShapeAnim_Interpolate(ShapeKeyAnim *shapeKeyAnim, void *outSize, void *outRotation, void *keys,
    unsigned char stride, void *current, float ratio)
{
    int isSpline = ((K *)current)->flags & KEY_CURVE_SPLINE;
    if (isSpline == 0) {
        Vfpu_Vec3Lerp((Vec3 *)outSize, &((K *)current)->a0, &((K *)current)->b0, ratio);
        Vfpu_Vec3Lerp((Vec3 *)outRotation, &((K *)current)->a1, &((K *)current)->b1, ratio);
    } else if (isSpline == KEY_CURVE_SPLINE) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((Addr)((void *)shapeKeyAnim), (UAddr)keys, stride, (unsigned int *)&e0,
            (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(outSize, &e0->v0, &e1->v0, &e2->v0, &e3->v0, ratio);
        sceVfpuVector3Hermite(outRotation, &e0->v1, &e1->v1, &e2->v1, &e3->v1, ratio);
    }
}

void EmitterShapeAnim_Update(ShapeKeyAnim *shapeKeyAnim, Addr keys)
{
    void *current = KeyAnim_Advance((KeyAnim *)shapeKeyAnim, (void *)keys, 0x20, g_EffectStep);
    float ratio;
    if (!current)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)shapeKeyAnim, (void *)keys, 0x20);
    if (ratio == 0.0f)
        return;
    EmitterShapeAnim_Interpolate(shapeKeyAnim, ((char *)&shapeKeyAnim->size), ((char *)&shapeKeyAnim->rotation),
        (void *)keys, 0x20, current, ratio);
}
