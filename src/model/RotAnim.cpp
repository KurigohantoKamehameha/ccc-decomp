#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/random_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/value_anims.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

struct V {
    int pad[2];
    float v[3];
};

struct K {
    char pad[3];
    char flags;
    int pad4;
    V a;
    char padx[0x1C - 8 - sizeof(V)];
    V b;
};

struct E {
    int pad[2];
    V v;
};

void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *out, void *keys, unsigned char stride, void *key, float ratio)
{
    int k = ((K *)key)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp(out, (Vec3 *)(&((K *)key)->a), (Vec3 *)(&((K *)key)->b), ratio);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)rotKeyAnim), (unsigned int)keys, stride, (unsigned int *)&e0,
            (unsigned int *)&e1, (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite((void *)out, &e0->v, &e1->v, &e2->v, &e3->v, ratio);
    }
}

void RotAnim_Update(RotKeyAnim *rotKeyAnim, int keys)
{
    void *key = KeyAnim_Advance((KeyAnim *)rotKeyAnim, (void *)keys, 0x14, g_ParticleStep);
    float ratio;
    if (!key)
        return;
    ratio = KeyAnim_GetRatio((KeyAnim *)rotKeyAnim, (void *)keys, 0x14);
    if (ratio == 0.0f)
        return;
    RotAnim_Interpolate(rotKeyAnim, &rotKeyAnim->angles, (void *)keys, 0x14, key, ratio);
    if (rotKeyAnim->flags & 8)
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
    if (rotKeyAnim->scale != 0.0f)
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
}

void RotAnim_Init(RotKeyAnim *rotKeyAnim, int keys)
{
    VecKey *firstKey;
    KeyAnim_Clear((KeyAnim *)rotKeyAnim);
    if (!keys)
        return;
    firstKey = (VecKey *)KeyAnim_GetKey(keys, 0x14, 0);
    switch (RotationKeys_GetMode((char *)keys)) {
    case 0:
        rotKeyAnim->velocity.x = 0.0f;
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)keys);
        break;
    case 2:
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
        rotKeyAnim->flags |= 8;
    }
    if (RotationKeys_HasRandomScale((char *)keys)) {
        rotKeyAnim->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
    } else {
        rotKeyAnim->scale = 0.0f;
    }
    KeyAnim_CheckKeys((KeyAnim *)rotKeyAnim, keys, 0x14);
}
