#include "game/actor.h"
#include "game/vec.h"

extern int func_08968438(void *name);
extern Vec3 *func_089683F0(int id, void *scratch);
extern void Actor_SetPos(Actor *self, float x, float y, float z);

void Actor_SetPosByName(Actor *self, void *name, int flags, float speed)
{
    int id = func_08968438(name);
    int scratch;

    if (id != -1) {
        Vec3 *position = func_089683F0(id, &scratch);
        Actor_SetPos(self, position->x, position->y, position->z);

        self->followPath = id;
        self->followIndex = 0;
        self->followSpeed = speed;
        self->followFlags |= 1;
        self->followFlags &= ~2u;
        self->followFlags |= flags;
    }
}
