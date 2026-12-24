#include "game/vec.h"
#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/random_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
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
}
