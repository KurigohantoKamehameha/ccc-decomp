#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

void KeyAnim_Clear(RotKeyAnim *);
VecKey *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(RotKeyAnim *, int, int);
float Random_FloatSigned(void);
int func_08956144(int);
int func_08956150(int);
float func_0895615C(int);
float func_08956168(int);
float func_08956174(int);
void RotAnim_Init(RotKeyAnim *o, int e)
{
    VecKey *k;
    KeyAnim_Clear(o);
    if (!e) return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    switch (func_08956144(e)) {
    case 0:
        o->velocity.x = 0.0f;
        o->velocity.y = 0.0f;
        o->velocity.z = Random_FloatSigned() * func_08956174(e);
        break;
    case 2:
        o->velocity.x = Random_FloatSigned() * func_0895615C(e);
        o->velocity.y = 0.0f;
        o->velocity.z = Random_FloatSigned() * func_08956174(e);
        break;
    default:
        o->velocity.x = Random_FloatSigned() * func_0895615C(e);
        o->velocity.y = Random_FloatSigned() * func_08956168(e);
        o->velocity.z = Random_FloatSigned() * func_08956174(e);
        break;
    }
    o->angles = k->value;
    if (o->velocity.x != 0.0f || o->velocity.y != 0.0f || o->velocity.z != 0.0f) {
        Vfpu_Vec3Add(&o->angles, &o->angles, &o->velocity);
        o->flags |= 8;
    }
    if (func_08956150(e)) {
        o->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&o->angles, &o->angles, o->scale);
    } else {
        o->scale = 0.0f;
    }
    KeyAnim_CheckKeys(o, e, 0x14);
}
