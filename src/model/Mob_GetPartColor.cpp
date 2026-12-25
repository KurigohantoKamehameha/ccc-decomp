#include "game/mob_part.h"
#include "game/mob_layout.h"

extern "C" LayoutColor Mob_GetPartColor(MobLayout *g, int idx)
{
    LayoutColor r;
    if (!g || !((MobPart *)g->parts) || idx < 0 || idx >= g->count) {
        r.word = -1;
        return r;
    }
    return ((MobPart *)g->parts)[idx].color;
}
