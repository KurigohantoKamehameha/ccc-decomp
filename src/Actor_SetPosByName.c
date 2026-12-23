#include "game/actor.h"
#include "game/vec.h"

extern int Field_FindPoint(void *name);
extern Vec3 *Field_GetPoint(int id, void *scratch);
extern void Actor_SetPos(Actor *self, float x, float y, float z);

void Actor_SetPosByName(Actor *self, void *name, int flags, float speed)
{
    int id = Field_FindPoint(name);
    int scratch;

    if (id != -1) {
        Vec3 *position = Field_GetPoint(id, &scratch);
        Actor_SetPos(self, position->x, position->y, position->z);

        self->followPath = id;
        self->followIndex = 0;
        self->followSpeed = speed;
        self->followFlags |= 1;
        self->followFlags &= ~2u;
        self->followFlags |= flags;
    }
}
