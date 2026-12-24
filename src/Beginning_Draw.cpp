#include "game/beginning.h"
#include "game/mob.h"
#include "game/beginning_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

void Beginning_Draw(Beginning *s)
{
    if (s->state == 10)
        Mob_Draw(((struct Mob *)s->mob)->layout, 0.0f, 0.0f, 0);
}
