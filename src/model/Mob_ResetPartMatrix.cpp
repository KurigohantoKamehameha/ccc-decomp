#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/vec.h"

extern "C" int Mob_ResetPartMatrix(MobLayout *layout, int i)
{
    if (!layout || !layout->parts || i < 0)
        return 0;
    *(Mat4 *)((MobPart *)layout->parts)[i].mtx = layout->matrix;
    return 1;
}
