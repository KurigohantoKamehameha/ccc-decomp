#include "game/actor.h"
typedef struct {
    float x, y, z;
} Vec;



extern int func_08968438(void *name);
extern Vec *func_089683F0(int id, void *scratch);
extern void Actor_SetPos(Actor *self, float x, float y, float z);

void Actor_SetPosByName(Actor *self, void *name, int flags, float speed)
{
    int id = func_08968438(name);
    int scratch;

    if (id != -1) {
        Vec *position = func_089683F0(id, &scratch);
        Actor_SetPos(self, position->x, position->y, position->z);

        self->f984 = id;
        self->f988 = 0;
        self->f98C = speed;
        self->f980 |= 1;
        self->f980 &= ~2u;
        self->f980 |= flags;
    }
}
