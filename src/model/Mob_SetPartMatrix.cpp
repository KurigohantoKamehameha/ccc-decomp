#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/vec.h"

extern "C" int Mob_SetPartMatrix(MobLayout *layout, int i, const Mat4 *m)
{
    if (!layout || !layout->parts || i < 0 || !m)
        return 0;
    *(Mat4 *)((MobPart *)layout->parts)[i].mtx = *m;
    return 1;
}
