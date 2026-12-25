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

void RotAnim_Interpolate(RotKeyAnim *rotKeyAnim, Vec3 *o, void *q, unsigned char m, void *c, float f)
{
    int k = ((K *)c)->flags & 0x10;
    if (k == 0) {
        Vfpu_Vec3Lerp(o, (Vec3 *)(&((K *)c)->a), (Vec3 *)(&((K *)c)->b), f);
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        KeyAnim_GetSplineKeys((int)((void *)rotKeyAnim), (unsigned int)q, m, (unsigned int *)&e0, (unsigned int *)&e1,
            (unsigned int *)&e2, (unsigned int *)&e3);
        sceVfpuVector3Hermite((void *)o, &e0->v, &e1->v, &e2->v, &e3->v, f);
    }
}

void RotAnim_Update(RotKeyAnim *rotKeyAnim, int k)
{
    void *e = KeyAnim_Advance((KeyAnim *)rotKeyAnim, (void *)k, 0x14, g_ParticleStep);
    float f;
    if (!e)
        return;
    f = KeyAnim_GetRatio((KeyAnim *)rotKeyAnim, (void *)k, 0x14);
    if (f == 0.0f)
        return;
    RotAnim_Interpolate(rotKeyAnim, &rotKeyAnim->angles, (void *)k, 0x14, e, f);
    if (rotKeyAnim->flags & 8)
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
    if (rotKeyAnim->scale != 0.0f)
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
}

void RotAnim_Init(RotKeyAnim *rotKeyAnim, int e)
{
    VecKey *k;
    KeyAnim_Clear((KeyAnim *)rotKeyAnim);
    if (!e)
        return;
    k = (VecKey *)KeyAnim_GetKey(e, 0x14, 0);
    switch (RotationKeys_GetMode((char *)e)) {
    case 0:
        rotKeyAnim->velocity.x = 0.0f;
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)e);
        break;
    case 2:
        rotKeyAnim->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX((char *)e);
        rotKeyAnim->velocity.y = 0.0f;
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)e);
        break;
    default:
        rotKeyAnim->velocity.x = Random_FloatSigned() * RotationKeys_GetRandomX((char *)e);
        rotKeyAnim->velocity.y = Random_FloatSigned() * RotationKeys_GetRandomY((char *)e);
        rotKeyAnim->velocity.z = Random_FloatSigned() * RotationKeys_GetRandomZ((char *)e);
        break;
    }
    rotKeyAnim->angles = k->value;
    if (rotKeyAnim->velocity.x != 0.0f || rotKeyAnim->velocity.y != 0.0f || rotKeyAnim->velocity.z != 0.0f) {
        Vfpu_Vec3Add(&rotKeyAnim->angles, &rotKeyAnim->angles, &rotKeyAnim->velocity);
        rotKeyAnim->flags |= 8;
    }
    if (RotationKeys_HasRandomScale((char *)e)) {
        rotKeyAnim->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&rotKeyAnim->angles, &rotKeyAnim->angles, rotKeyAnim->scale);
    } else {
        rotKeyAnim->scale = 0.0f;
    }
    KeyAnim_CheckKeys((KeyAnim *)rotKeyAnim, e, 0x14);
}
