#include "game/actor.h"

extern "C" {
void Actor_UpdateWorldMatrix(Actor *);

void Actor_SetPos(Actor *actor, float x, float y, float z)
{
    Vec3WA *position;
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    actor->position.x = x;
    actor->position.y = y;
    actor->position.z = z;
    position = &actor->position;
    if (position) {
        actor->model.position.x = position->x;
        actor->model.position.y = position->y;
        actor->model.position.z = position->z;
    }
    Actor_UpdateWorldMatrix(actor);
}
}
