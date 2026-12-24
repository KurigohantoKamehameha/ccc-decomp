#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"

extern "C" {
void Mob_MoveRootParts(MobLayout *s, Vec3 *d)
{
    int i;
    if (s == 0 || ((MobPart *)s->parts) == 0)
        return;
    for (i = 0; i < s->count; i++) {
        MobPart *p = &((MobPart *)s->parts)[i];
        if ((p->flags & 1) && p->parent == -1) {
            p->x += d->x;
            p->baseX = p->x;
            p->y += d->y;
            p->baseY = p->y;
            p->z += d->z;
            p->baseZ = p->z;
            p->flags |= 2;
        }
    }
}
}
