#include "game/addr.h"
#include "game/key_anim_funcs.h"
#include "game/offset_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/key_anim.h"

struct OffsetKeyAnim {
    int time;
    char b0 : 2;
    char active : 1;
    char pad[3];
    Vec3 offset;
};

void OffsetAnim_Init(void *anim, Addr keys)
{
    OffsetKeyAnim *o = (OffsetKeyAnim *)anim;
    KeyAnim_Clear((KeyAnim *)o);
    if (keys) {
        Vec3 *src = &((VecKey *)KeyAnim_GetKey(keys, 0x14, 0))->value;
        o->offset = *src;
        if (o->offset.x != 0.0f || o->offset.y != 0.0f || o->offset.z != 0.0f)
            o->active = 1;
        KeyAnim_CheckKeys((KeyAnim *)o, keys, 0x14);
    }
}

void OffsetAnim_Interpolate(void *anim, float *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int curve = ((VecKey *)key)->curve & KEY_CURVE_SPLINE;
    if (curve == 0) {
        Vfpu_Vec3Lerp((Vec3 *)out, &((VecKey *)key)[0].value, &((VecKey *)key)[1].value, ratio);
    } else if (curve == KEY_CURVE_SPLINE) {
        VecKey *k0, *k1, *k2, *k3;
        KeyAnim_GetSplineKeys((Addr)anim, (UAddr)keys, stride, (unsigned int *)&k0, (unsigned int *)&k1,
            (unsigned int *)&k2, (unsigned int *)&k3);
        sceVfpuVector3Hermite((void *)out, &k0->value, &k1->value, &k2->value, &k3->value, ratio);
    }
}

void OffsetAnim_Update(void *anim, Addr keys)
{
    char *key = (char *)KeyAnim_Advance((KeyAnim *)((OffsetKeyAnim *)anim), (void *)keys, 0x14, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)((OffsetKeyAnim *)anim), (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    OffsetAnim_Interpolate((OffsetKeyAnim *)anim, &((OffsetKeyAnim *)anim)->offset.x, (void *)keys, 0x14, key, ratio);
    ((OffsetKeyAnim *)anim)->active = ((OffsetKeyAnim *)anim)->offset.x != 0.0f ||
                                      ((OffsetKeyAnim *)anim)->offset.y != 0.0f ||
                                      ((OffsetKeyAnim *)anim)->offset.z != 0.0f;
}
