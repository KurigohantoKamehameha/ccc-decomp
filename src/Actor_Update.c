#include "game/vec.h"
#include "game/actor.h"
void Actor_UpdateMovement(Actor *);
void Actor_UpdateFade(Actor *);
void Actor_UpdateFace(Actor *);
void Actor_UpdateTint(Actor *);
void PaletteAnim_Update(PaletteAnim *);
void Model_Update(Model *);
void Actor_Update(Actor *actor)
{
    int i;
    PaletteAnim *entry;
    Vec4 *pos;
    Vec4 *angle;
    Actor_UpdateMovement(actor);
    Actor_UpdateFade(actor);
    Actor_UpdateFace(actor);
    Actor_UpdateTint(actor);
    i = 0;
    entry = actor->paletteAnims;
    pos = (Vec4 *)&actor->position;
    do {
        PaletteAnim_Update(entry);
        ++i;
        ++entry;
    } while (i < 4);
    angle = (Vec4 *)&actor->rot;
    actor->model.rotation.x = angle->x;
    actor->model.rotation.y = angle->y;
    actor->model.rotation.z = angle->z;
    if (pos) {
        actor->model.position.x = pos->x;
        actor->model.position.y = pos->y;
        actor->model.position.z = pos->z;
    }
    Model_Update(&actor->model);
}
