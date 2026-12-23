#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct O { char p0[4]; signed char flags; char p5[3]; float scale; Vec3 vel; Vec3 pos; } O;
typedef struct K { char p0[8]; Vec3 pos; } K;
void KeyAnim_Clear(O *);
K *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(O *, int, int);
float Random_FloatSigned(void);
int func_08956144(int);
int func_08956150(int);
float func_0895615C(int);
float func_08956168(int);
float func_08956174(int);
void RotAnim_Init(O *o, int e)
{
    K *k;
    KeyAnim_Clear(o);
    if (!e) return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    switch (func_08956144(e)) {
    case 0:
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        o->vel.z = Random_FloatSigned() * func_08956174(e);
        break;
    case 2:
        o->vel.x = Random_FloatSigned() * func_0895615C(e);
        o->vel.y = 0.0f;
        o->vel.z = Random_FloatSigned() * func_08956174(e);
        break;
    default:
        o->vel.x = Random_FloatSigned() * func_0895615C(e);
        o->vel.y = Random_FloatSigned() * func_08956168(e);
        o->vel.z = Random_FloatSigned() * func_08956174(e);
        break;
    }
    o->pos = k->pos;
    if (o->vel.x != 0.0f || o->vel.y != 0.0f || o->vel.z != 0.0f) {
        Vfpu_Vec3Add(&o->pos, &o->pos, &o->vel);
        o->flags |= 8;
    }
    if (func_08956150(e)) {
        o->scale = Random_FloatSigned();
        Vfpu_Vec3Scale(&o->pos, &o->pos, o->scale);
    } else {
        o->scale = 0.0f;
    }
    KeyAnim_CheckKeys(o, e, 0x14);
}
