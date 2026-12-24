#include "game/actor_funcs.h"
#include "game/vec.h"

extern "C" {
extern int Field_FindPoint(void *name);
extern Vec3 *Field_GetPoint(int id, void *scratch);

void Actor_SetPosByName(Actor *self, const char *name, float speed, int flags)
{
    int id = Field_FindPoint((void *)name);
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
}
