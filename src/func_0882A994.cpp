extern "C" {
#include "game/funcs.h"
}
struct Point { float x, y, z; };
struct __attribute__((aligned(16))) Vector { float x, y, z; };
struct PathActor { char pad00[0x380]; Vector position; char pad390[0x10]; int path; };
extern "C" const Point *func_089683F0(int, int *);
extern "C" Vector *Actor_GetPos(PathActor *, Vector *);
extern "C" int func_08964E6C(int, Vector *, const Vector *, const Vector *);
static inline void SetPoint(Vector &v, const Point *points, int i)
{
    v.x = points[i].x;
    v.y = points[i].y;
    v.z = points[i].z;
}
extern "C" int func_0882A994(PathActor *actor)
{
    int path = actor->path;
    int count = 0;
    if (path == -1)
        return 0;
    Vector result, start, end;
    const Point *points = func_089683F0(path, &count);
    if (!points)
        return 0;
    Actor_GetPos(actor, &actor->position);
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
