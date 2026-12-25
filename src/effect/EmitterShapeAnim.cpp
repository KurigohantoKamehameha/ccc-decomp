#include "game/effect_globals.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/key_anim.h"
#include "game/key_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

void EmitterShapeAnim_Init(ShapeKeyAnim *shapeKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)shapeKeyAnim);
    if (k) {
        shapeKeyAnim->size = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 8);
        shapeKeyAnim->rotation = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 0x14);
        KeyAnim_CheckKeys((KeyAnim *)shapeKeyAnim, k, 0x20);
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

void EmitterShapeAnim_Interpolate(
    ShapeKeyAnim *shapeKeyAnim, void *o1, void *o2, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp((Vec3 *)o1, &((K *)c)->a0, &((K *)c)->b0, f);
        Vfpu_Vec3Lerp((Vec3 *)o2, &((K *)c)->a1, &((K *)c)->b1, f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)shapeKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite(o1, &e0->v0, &e1->v0, &e2->v0, &e3->v0, f);
        sceVfpuVector3Hermite(o2, &e0->v1, &e1->v1, &e2->v1, &e3->v1, f);
    }
}

void EmitterShapeAnim_Update(ShapeKeyAnim *shapeKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)shapeKeyAnim, (void *)k, 0x20, g_EffectStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)shapeKeyAnim, (void *)k, 0x20);
    if (f == 0.0f)
        return;
    EmitterShapeAnim_Interpolate(
        shapeKeyAnim, ((char *)&shapeKeyAnim->size), ((char *)&shapeKeyAnim->rotation), (void *)k, 0x20, e, f);
}
