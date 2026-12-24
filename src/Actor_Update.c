#include "game/vec.h"
#include "game/actor.h"
extern void Actor_UpdateMovement(Actor *);
extern void Actor_UpdateFade(Actor *);
extern void Actor_UpdateFace(Actor *);
extern void Actor_UpdateTint(Actor *);
extern void PaletteAnim_Update(ActorSlot *);
extern void Model_Update(void *);
void Actor_Update(Actor *actor)
{
    int i;
    ActorSlot *entry;
    Vec4 *pos;
    Vec4 *angle;
    Actor_UpdateMovement(actor);
    Actor_UpdateFade(actor);
    Actor_UpdateFace(actor);
    Actor_UpdateTint(actor);
    i = 0;
    entry = actor->slots;
    pos = ((Vec4 *)&actor->position);
    do {
        PaletteAnim_Update(entry);
        ++i;
        ++entry;
    } while (i < 4);
    angle = ((Vec4 *)&actor->rot);
    actor->resource.rotation.x = angle->x;
    actor->resource.rotation.y = angle->y;
    actor->resource.rotation.z = angle->z;
    if (pos) {
        actor->resource.position.x = pos->x;
        actor->resource.position.y = pos->y;
        actor->resource.position.z = pos->z;
    }
    Model_Update(((char *)&actor->resource));
}
