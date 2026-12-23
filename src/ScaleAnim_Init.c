#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/value_anims.h"

void KeyAnim_Clear(ScaleKeyAnim *);
VecKey *KeyAnim_GetKey(int, int, void *);
void KeyAnim_CheckKeys(ScaleKeyAnim *, int, int);
float Random_FloatHalf(void);
float func_08956110(int);
float func_08956118(int);
float func_08956120(int);
float func_08956128(int);
void func_08998824(Vec3 *, Vec3 *, Vec3 *);
void ScaleAnim_Init(ScaleKeyAnim *o, int e, int each)
{
    VecKey *k;
    KeyAnim_Clear(o);
    if (!e) return;
    k = KeyAnim_GetKey(e, 0x14, 0);
    o->baseScale = k->value;
    if (each) {
        if (func_08956120(e) < 0.0f && func_08956128(e) < 0.0f) {
            if (func_08956118(e) != 0.0f) {
                float s = 1.0f - Random_FloatHalf() * func_08956118(e);
                o->scale.z = s;
                o->scale.y = s;
                o->scale.x = s;
                func_08998824(&o->baseScale, &o->baseScale, &o->scale);
                o->flags |= 8;
            }
        } else if (func_08956118(e) != 0.0f || func_08956120(e) != 0.0f || func_08956128(e) != 0.0f) {
            o->scale.x = 1.0f - Random_FloatHalf() * func_08956118(e);
            o->scale.y = 1.0f - Random_FloatHalf() * func_08956120(e);
            o->scale.z = 1.0f - Random_FloatHalf() * func_08956128(e);
            func_08998824(&o->baseScale, &o->baseScale, &o->scale);
            o->flags |= 8;
        }
    }
    if (func_08956110(e) != 1.0f) {
        Vfpu_Vec3Scale(&o->baseScale, &o->baseScale, func_08956110(e));
        o->flags |= 4;
    }
    KeyAnim_CheckKeys(o, e, 0x14);
}
