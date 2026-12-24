extern "C" {
#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/dungeon_map_funcs.h"
#include "game/field_funcs.h"
}

static inline void SetPoint(Vec3A &v, const Vec3 *points, int i)
{
    v.x = points[i].x;
    v.y = points[i].y;
    v.z = points[i].z;
}

int Actor_IsOnPath(Actor *actor)
{
    int path = actor->pathId;
    int count = 0;
    if (path == -1)
        return 0;
    Vec3A result, start, end;
    const Vec3 *points = (const Vec3 *)Field_GetPoint(path, (int)&count);
    if (!points)
        return 0;
    Actor_GetPos(actor, &actor->aiPos);
    for (int i = 0; i < count; i++) {
        SetPoint(start, points, i);
        if (i >= count - 1)
            break;
        SetPoint(end, points, i + 1);
        int field = BgField_Get();
        if (field && DungeonMap_IsBetween((void *)field, (Vec3 *)&result, (Vec3 *)&start, (Vec3 *)&end))
            return 1;
    }
    return 0;
}
