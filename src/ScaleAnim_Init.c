#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct O { char p0[4]; signed char flags; char p5[3]; Vec3 scl; Vec3 pos; } O;
typedef struct K { char p0[8]; Vec3 pos; } K;
void KeyAnim_Clear(O *);
K *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(O *, int, int);
float Random_FloatHalf(void);
float func_08956110(int);
float func_08956118(int);
float func_08956120(int);
float func_08956128(int);
void func_08998824(Vec3 *, Vec3 *, Vec3 *);
void ScaleAnim_Init(O *o, int e, int each)
{
    K *k;
    KeyAnim_Clear(o);
    if (!e) return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    o->pos = k->pos;
    if (each) {
        if (func_08956120(e) < 0.0f && func_08956128(e) < 0.0f) {
            if (func_08956118(e) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * func_08956118(e);
                o->scl.z = s;
                o->scl.y = s;
                o->scl.x = s;
                func_08998824(&o->pos, &o->pos, &o->scl);
                o->flags |= 8;
            }
        } else if (func_08956118(e) != 0.0f || func_08956120(e) != 0.0f || func_08956128(e) != 0.0f) {
            o->scl.x = 1.0f - Random_FloatHalf() * func_08956118(e);
            o->scl.y = 1.0f - Random_FloatHalf() * func_08956120(e);
            o->scl.z = 1.0f - Random_FloatHalf() * func_08956128(e);
            func_08998824(&o->pos, &o->pos, &o->scl);
            o->flags |= 8;
        }
    }
    if (func_08956110(e) != 1.0f) {
        Vfpu_Vec3Scale(&o->pos, &o->pos, func_08956110(e));
        o->flags |= 4;
    }
    KeyAnim_CheckKeys(o, e, 0x14);
}
