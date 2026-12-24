#include "game/actor.h"

extern "C" Vec3WA *Actor_BackupPos(Actor *actor)
{
    actor->position.x = actor->pos.x;
    actor->position.y = actor->pos.y;
    actor->position.z = actor->pos.z;
    return &actor->position;
}
