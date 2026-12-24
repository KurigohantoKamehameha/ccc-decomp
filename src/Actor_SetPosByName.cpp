#include "game/actor_funcs.h"
#include "game/vec.h"
#include "game/field_funcs.h"

extern "C" {
void Actor_SetPosByName(Actor *self, const char *name, float speed, int flags)
{
    int id = Field_FindPoint((int)((void *)name));
    int scratch;

    if (id != -1) {
        Vec3 *position = (Vec3 *)Field_GetPoint(id, (int)&scratch);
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
