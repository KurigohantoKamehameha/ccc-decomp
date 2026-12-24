#include "game/choice.h"
#include "game/mob.h"
#include "game/choice_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
void Choice_DrawAll(Choice *o, int arg1, int arg2, int arg3)
{
    int i;
    Mob_Draw((Script *)(int)(((struct Mob *)o->mob)->layout), 0.0f, 0.0f, 0);
    for (i = 0; i < o->rowCount; i++)
        Choice_Draw(o, i);
    MenuIndicator_Draw((Layout *)o->surface);
}
}
