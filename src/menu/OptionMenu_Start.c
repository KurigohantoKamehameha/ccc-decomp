#include "game/option_menu.h"
#include "game/option_menu_globals.h"
#include "game/option_menu_funcs.h"

void OptionMenu_Start(void)
{
    OptionMenuParams p;
    if (g_OptionMenu) {
        p.started = g_OptionMenu->params.started;
        p.finished = g_OptionMenu->params.finished;
        p.started = 1;
        OptionMenu_SetParam(((char *)&g_OptionMenu->state), &p);
    }
}
