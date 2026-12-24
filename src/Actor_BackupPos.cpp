#include "game/actor.h"
Actor;

extern "C" void *Actor_BackupPos(Actor *actor)
{
    actor->position.x = actor->pos.x;
    actor->position.y = actor->pos.y;
    actor->position.z = actor->pos.z;
    return (void*)((char *)&actor->position);
}
