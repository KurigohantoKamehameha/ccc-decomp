#include "game/save.h"
#include "game/actor.h"
#include "game/design_parts.h"

extern "C" {
float Actor_GetYaw(Actor *);
void *BgField_GetDesign(void);
DesignMarker *DesignData_FindStartMarker(void *, int);
void Actor_TurnToRad(Actor *, float, float);
float Actor_ResolveTurnAngle(Actor *, int, float);

inline int GetStartMarkerId(Actor *actor)
{
    int id = 0;
    switch (actor->group) {
    case 0:
        id = g_GameState.entryPoint;
        break;
    case 1:
        id = 1;
        break;
    }
    return id;
}

inline float ResolveFrom(Actor *actor, int mode, float angle) { return Actor_ResolveTurnAngle(actor, mode, angle); }

float Actor_ResolveTurnAngle(Actor *actor, int mode, float angle)
{
    switch (mode) {
    case 0:
        break;
    case 1:
    case 3:
        angle += Actor_GetYaw(actor->leader);
        break;
    case 2:
        angle += Actor_GetYaw(actor->partner);
        break;
    case 4:
        if (actor->flags & ACTOR_IS_MASTER) {
            DesignMarker *marker = DesignData_FindStartMarker(BgField_GetDesign(), GetStartMarkerId(actor));
            if (marker)
                angle += marker->rotation.y;
        } else {
            float result = ResolveFrom(actor, 3, angle);
            return result;
        }
        break;
    case 5:
        Actor_TurnToRad(actor, actor->returnYaw, angle);
        actor->flags &= ~0x10u;
        break;
    }
    return angle;
}
}
