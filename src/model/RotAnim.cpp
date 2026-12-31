#include "game/addr.h"
#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/key_anim.h"
#include "game/emitter.h"

void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int curve = ((VecKey *)key)->curve & KEY_CURVE_SPLINE;
    if (curve == 0) {
        Vfpu_Vec3Lerp(out, &((VecKey *)key)[0].value, &((VecKey *)key)[1].value, ratio);
    } else if (curve == KEY_CURVE_SPLINE) {
        VecKey *k0, *k1, *k2, *k3;
        KeyAnim_GetSplineKeys((Addr)((void *)rotKeyAnim), (UAddr)keys, stride, (unsigned int *)&k0, (unsigned int *)&k1,
            (unsigned int *)&k2, (unsigned int *)&k3);
        sceVfpuVector3Hermite((void *)out, &k0->value, &k1->value, &k2->value, &k3->value, ratio);
    }
}

void RotAnim_Update(RotKeyAnim *rotKeyAnim, Addr keys)
{
    void *key = KeyAnim_Advance((KeyAnim *)rotKeyAnim, (void *)keys, 0x14, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)rotKeyAnim, (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    RotAnim_Interpolate(rotKeyAnim, &rotKeyAnim->angles, (void *)keys, 0x14, key, ratio);
    if (rotKeyAnim->flags & KEY_ANIM_RANDOM)
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
    if (rotKeyAnim->scale != 0.0f)
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
}

void RotAnim_Init(RotKeyAnim *rotKeyAnim, Addr keys)
{
    VecKey *firstKey;
    KeyAnim_Clear((KeyAnim *)rotKeyAnim);
    if (!keys)
        return;
    firstKey = (VecKey *)KeyAnim_GetKey(keys, 0x14, 0);
    switch (RotationKeys_GetMode((char *)keys)) {
    case ROTATION_FACE_CAMERA:
        rotKeyAnim->velocity.x = 0.0f;
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)keys);
        break;
    case ROTATION_UPRIGHT:
        rotKeyAnim->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX((char *)keys);
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)keys);
        break;
    default:
        rotKeyAnim->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX((char *)keys);
        rotKeyAnim->velocity.y = Random_FloatSigned() * RotationKeys_GetRandomY((char *)keys);
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)keys);
        break;
    }
    rotKeyAnim->angles = firstKey->value;
    if (rotKeyAnim->velocity.x != 0.0f || rotKeyAnim->velocity.y != 0.0f || rotKeyAnim->velocity.z != 0.0f) {
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
        rotKeyAnim->flags |= KEY_ANIM_RANDOM;
    }
    if (RotationKeys_HasRandomScale((char *)keys)) {
        rotKeyAnim->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
    } else {
        rotKeyAnim->scale = 0.0f;
    }
    KeyAnim_CheckKeys((KeyAnim *)rotKeyAnim, keys, 0x14);
}
