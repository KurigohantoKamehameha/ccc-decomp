#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"

extern "C" {
void Mob_MoveRootParts(MobLayout *layout, Vec3 *delta)
{
    int i;
    if (layout == 0 || ((MobPart *)layout->parts) == 0)
        return;
    for (i = 0; i < layout->count; i++) {
        MobPart *part = &((MobPart *)layout->parts)[i];
        if ((part->flags & 1) && part->parent == -1) {
            part->x += delta->x;
            part->baseX = part->x;
            part->y += delta->y;
            part->baseY = part->y;
            part->z += delta->z;
            part->baseZ = part->z;
            part->flags |= 2;
        }
    }
}
}
