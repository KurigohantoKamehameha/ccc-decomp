#include "game/angle.h"
#include "game/actor.h"
#include "game/mat4_axes.h"
#include "game/save.h"
#include "game/vec_ops.h"
#include "game/bg_field_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/model_funcs.h"
#include "game/libc_funcs.h"
#include "game/design_data_funcs.h"

using namespace vec_ops;

extern "C" {
void Actor_GetPos(Actor *, Pos3W *);
float Actor_GetYaw(Actor *);
Actor *Actor_FindByKind(int);

inline int GetStartMarkerId(const int &group)
{
    int id = 0;
    switch (group) {
    case 0:
        id = g_GameState.entryPoint;
        break;
    case 1:
        id = 1;
        break;
    }
    return id;
}

Pos3W *Actor_ResolvePosition(Actor *actor, int kind, Pos3W *out, float x, float y, float z)
{
    Pos3W t, p;

    struct {
        Pos3W right, up, forward, pos;
    } matrix;

    Pos3W found;
    switch (kind) {
    case 0:
        t.x = x;
        t.y = y;
        t.z = z;
        *out = t;
        break;
    case 1:
        t.x = x;
        t.y = y;
        t.z = z;
        Actor_GetPos(actor->leader, &p);
        t += p;
        *out = t;
        break;
    case 2:
        t.x = x;
        t.y = y;
        t.z = z;
        Actor_GetPos(actor->partner, &p);
        t += p;
        *out = t;
        break;
    case 3: {
        float dist = x;
        t.y = y;
        float ang = z * DEG_TO_RAD;
        ang += Actor_GetYaw(actor->leader);
        t.x = sinf(ang) * dist;
        t.z = cosf(ang) * dist;
        Actor_GetPos(actor->leader, &p);
        t += p;
        *out = t;
        break;
    }
    case 4:
        if (actor->flags & ACTOR_IS_MASTER) {
            void *map = (void *)BgField_GetDesign();
            Pos3W *marker;
            int id = GetStartMarkerId(actor->group);
            marker = (Pos3W *)DesignData_FindStartMarker((DesignData *)map, id);
            if (marker)
                *out = *marker;
            else {
                out->x = 0.0f;
                out->y = 0.0f;
                out->z = 0.0f;
            }
        } else
            return Actor_ResolvePosition(actor, 3, out, -1.5f, 0.0f, 0.0f);
        break;
    case 5:
        Model_GetWorldMatrixById(&actor->model, 0, (Mat4Axes *)&matrix);
        Copy(*out, matrix.pos);
        break;
    case 6: {
        int ok = 0;
        Actor *other = Actor_FindByKind((actor->group ^ 1) * 2);
        if (other) {
            if (NavGrid_FindNearbyCell(
                    (NavGrid *)BgField_GetNavigation(), (Vec3 *)((Pos3W *)&other->position), 2, (Vec3 *)&found)) {
                Copy(*out, found);
                ok = 1;
            }
        }
        if (!ok)
            *out = *(Pos3W *)&actor->position;
        break;
    }
    }
    return out;
}
}
