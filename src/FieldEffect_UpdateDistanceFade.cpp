#include "game/game_camera.h"
#include "game/vec.h"
#include "game/actor_funcs.h"

struct C {
    float r, g, b, a;
};

struct O {
    char p[0x40];
    Vec3A pos;
    char q[0x90];
    void *cb;
    char r[12];
    void *act;
    char s[0x3C];
    C col;
};

extern "C" {
extern GameCamera *g_Camera;
float Vfpu_Sqrtf(float);
void FieldEffect_IsVisible(void);
}

inline Vec3WA Pos(void *a)
{
    Vec3WA r;
    Vec3WA *p = Actor_BackupPos((Actor *)a);
    if (p)
        r = *p;
    return r;
}

inline Vec3WA GPos(GameCamera *g)
{
    Vec3WA r;
    r.x = g->target.x;
    r.y = g->target.y;
    r.z = g->target.z;
    return r;
}

extern "C" int FieldEffect_UpdateDistanceFade(void *o, int kind, float dist)
{
    C c;
    Vec3WA d;
    Vec3WA pos;
    Vec3WA t;
    Vec3WA u;
    Vec3WA *pu = &u;
    void *act;
    int ret = 1;
    void *a = Actor_FindByKind(g_Camera->actorKind);
    act = ((O *)o)->act;
    if (dist < 0.0f || !act)
        return 0;
    switch (kind) {
    case 3:
    case 4:
    case 6:
    case 7: {
        Vec3WA *p = Actor_BackupPos((Actor *)act);
        if (p)
            t = *p;
        pos = t;
    } break;
    case 5:
        pos.x = ((O *)o)->pos.x;
        pos.y = ((O *)o)->pos.y;
        pos.z = ((O *)o)->pos.z;
        break;
    }
    float x = pos.x, y = pos.y, z = pos.z;
    if (a)
        Actor_GetPos((Actor *)a, &d);
    else {
        GameCamera *g = g_Camera;
        u.x = g->target.x;
        u.y = g->target.y;
        u.z = g->target.z;
        d = u;
    }
    d.x -= x;
    d.y -= y;
    d.z -= z;
    float k = (dist - Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z)) / 5.0f;
    if (k > 1.0f)
        k = 1.0f;
    else if (k <= 0.0f)
        k = 0.0f;
    c.r = 1.0f;
    c.g = 1.0f;
    c.b = 1.0f;
    c.a = k;
    ((O *)o)->col = c;
    if (k == 0.0f) {
        ((O *)o)->cb = FieldEffect_IsVisible;
        ret = 0;
    } else
        ((O *)o)->cb = 0;
    return ret;
}
