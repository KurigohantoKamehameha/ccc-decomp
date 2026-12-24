extern "C" {
#include "game/save.h"
#include "game/actor.h"
struct Entry {
    char pad00[0x14];
    float offset;
};



inline int Index(Actor *actor)
{
    int index = 0;
    switch (actor->group) {
    case 0:
        index = g_GameState.entryPoint;
        break;
    case 1:
        index = 1;
        break;
    }
    return index;
}

float Actor_GetYaw(Actor *);
void *BgField_GetDesign(void);
Entry *DesignData_FindStartMarker(void *, int);
void Actor_TurnToRad(Actor *, float, float);
float Actor_ResolveTurnAngle(Actor *, int, float);

inline float WithMode(Actor *actor, int mode, float value)
{
    return Actor_ResolveTurnAngle(actor, mode, value);
}

float Actor_ResolveTurnAngle(Actor *actor, int mode, float value)
{
    switch (mode) {
    case 0:
        break;
    case 1:
    case 3:
        value += Actor_GetYaw(actor->leader);
        break;
    case 2:
        value += Actor_GetYaw(actor->partner);
        break;
    case 4:
        if (actor->flags & 0x4000) {
            Entry *entry = DesignData_FindStartMarker(BgField_GetDesign(), Index(actor));
            if (entry) value += entry->offset;
        } else {
            float result = WithMode(actor, 3, value);
            return result;
        }
        break;
    case 5:
        Actor_TurnToRad(actor, actor->returnYaw, value);
        actor->flags &= ~0x10u;
        break;
    }
    return value;
}
}
