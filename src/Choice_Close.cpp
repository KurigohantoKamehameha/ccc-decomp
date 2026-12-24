#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/choice_globals.h"

void Choice_Close(void)
{
    if (g_Choice == 0) {
        return;
    }
    Mob_Delete((Mob *)g_Choice->mob);
    g_Choice->done = 0x1;
    g_Choice = 0;
    return;
}
