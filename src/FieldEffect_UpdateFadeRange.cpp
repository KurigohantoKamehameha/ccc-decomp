#include "game/vec.h"
#include "game/effect.h"
#include "game/game_camera.h"
#include "game/actor_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/vfpu_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct FadeRange {
    float distance;
    float radius;
} FadeRange;

extern GameCamera *g_Camera;
int Camera_TestSphere(void *, Vec3 *, float);

int FieldEffect_UpdateFadeRange(Effect *o, void *arg, int arg2, int arg3)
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
    actor = Actor_FindByKind(g_Camera->actorKind);
    if (actor) {
        Actor_GetPos((Actor *)actor, &pos);
    } else {
        tmp.x = g_Camera->target.x;
        tmp.y = g_Camera->target.y;
        tmp.z = g_Camera->target.z;
        pos = tmp;
    }
    pos.x -= o->position.x;
    pos.y -= o->position.y;
    pos.z -= o->position.z;
    alpha = (range->distance - Vfpu_Sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z)) / 5.0f;
    if (alpha > 1.0f)
        alpha = 1.0f;
    else if (alpha <= 0.0f)
        alpha = 0.0f;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = alpha;
    (*(Vec4A *)&o->color) = col;
    if (alpha == 0.0f || !Camera_TestSphere(&g_Camera->camera.dirty, &o->position, range->radius)) {
        o->drawCallback = (void *)FieldEffect_IsVisible;
        ret = 0;
    } else {
        o->drawCallback = 0;
    }
    return ret;
}
#ifdef __cplusplus
}
#endif
