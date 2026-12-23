#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Global {
    char pad0[0x50];
    int f50;
    char pad54[0x2DC];
    Vec3 f330;
    char pad33C[0x80];
    int f3BC;
} Global;
typedef struct FadeRange { float distance; float radius; } FadeRange;
typedef struct Obj {
    char pad0[0xE0];
    void *callback;
    char padE4[0x24];
    Vec3 pos;
    char pad114[0x1C];
    Vec4A color;
} Obj;
extern Global *D_08A27468;
void *Actor_FindByKind(int);
void Actor_GetPos(void *, Vec3WA *);
float Vfpu_Sqrtf(float);
int Camera_TestSphere(void *, Vec3 *, float);
void FieldEffect_IsVisible(void);
int FieldEffect_UpdateFadeRange(Obj *o, void *arg)
{
    FadeRange *range = (FadeRange *)arg;
    Vec4A col;
    Vec3WA pos;
    Vec3WA tmp;
    Vec4A *pc = &col;
    Vec3WA *pt = &tmp;
    void *actor;
    float alpha;
    int ret = 1;
    actor = Actor_FindByKind(D_08A27468->f3BC);
    if (actor) {
        Actor_GetPos(actor, &pos);
    } else {
        tmp.x = D_08A27468->f330.x;
        tmp.y = D_08A27468->f330.y;
        tmp.z = D_08A27468->f330.z;
        pos = tmp;
    }
    pos.x -= o->pos.x;
    pos.y -= o->pos.y;
    pos.z -= o->pos.z;
    alpha = (range->distance - Vfpu_Sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z)) / 5.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    else if (alpha <= 0.0f) alpha = 0.0f;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = alpha;
    o->color = col;
    if (alpha == 0.0f || !Camera_TestSphere(&D_08A27468->f50, &o->pos, range->radius)) {
        o->callback = (void *)FieldEffect_IsVisible;
        ret = 0;
    } else {
        o->callback = 0;
    }
    return ret;
}
#ifdef __cplusplus
}
#endif
