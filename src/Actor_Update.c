#include "game/vec.h"
#include "game/actor.h"
extern void Actor_UpdateMovement(Actor *);
extern void Actor_UpdateFade(Actor *);
extern void Actor_UpdateFace(Actor *);
extern void Actor_UpdateTint(Actor *);
extern void PaletteAnim_Update(ActorSlot *);
extern void Model_Update(void *);
void Actor_Update(Actor *s)
{
    int i;
    ActorSlot *entry;
    Vec4 *pos;
    Vec4 *angle;
    Actor_UpdateMovement(s);
    Actor_UpdateFade(s);
    Actor_UpdateFace(s);
    Actor_UpdateTint(s);
    i = 0;
    entry = s->slots;
    pos = ((Vec4 *)&s->position);
    do {
        PaletteAnim_Update(entry);
        ++i;
        ++entry;
    } while (i < 4);
    angle = ((Vec4 *)&s->rot);
    s->resource.rotation.x = angle->x;
    s->resource.rotation.y = angle->y;
    s->resource.rotation.z = angle->z;
    if (pos) {
        s->resource.position.x = pos->x;
        s->resource.position.y = pos->y;
        s->resource.position.z = pos->z;
    }
    Model_Update(((char *)&s->resource));
}
