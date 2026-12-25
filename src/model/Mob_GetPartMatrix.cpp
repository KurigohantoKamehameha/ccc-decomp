#include "game/mob_layout.h"
#include "game/mob_part.h"

extern "C" int Mob_GetPartMatrix(MobLayout *layout, int i, float **out)
{
    if (layout && layout->parts && i >= 0) {
        *out = ((MobPart *)layout->parts)[i].mtx;
        return 1;
    }
    return 0;
}
