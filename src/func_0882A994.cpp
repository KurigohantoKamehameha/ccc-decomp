extern "C" {
#include "game/funcs.h"
#include "game/vec.h"
#include "game/actor.h"
}

extern "C" const Vec3 *func_089683F0(int, int *);
extern "C" Vec3A *Actor_GetPos(Actor *, Vec3A *);
extern "C" int func_08964E6C(int, Vec3A *, const Vec3A *, const Vec3A *);
static inline void SetPoint(Vec3A &v, const Vec3 *points, int i)
{
    v.x = points[i].x;
    v.y = points[i].y;
    v.z = points[i].z;
}
extern "C" int func_0882A994(Actor *actor)
{
    int path = actor->pathId;
    int count = 0;
    if (path == -1)
        return 0;
    Vec3A result, start, end;
    const Vec3 *points = func_089683F0(path, &count);
    if (!points)
        return 0;
    Actor_GetPos(actor, &actor->f380);
    for (int i = 0; i < count; i++) {
        SetPoint(start, points, i);
        if (i >= count - 1)
            break;
        SetPoint(end, points, i + 1);
        int field = BgField_Get();
        if (field && func_08964E6C(field, &result, &start, &end))
            return 1;
    }
    return 0;
}
