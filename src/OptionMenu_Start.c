#include "game/option_menu.h"

extern OptionMenu *g_OptionMenu;
extern void OptionMenu_SetParam(void *, OptionMenuParams *);
void OptionMenu_Start(void)
{
    OptionMenuParams p;
    if (g_OptionMenu) {
        p.f0 = g_OptionMenu->params.f0;
        p.f1 = g_OptionMenu->params.f1;
        p.f0 = 1;
        OptionMenu_SetParam(((char *)&g_OptionMenu->state), &p);
    }
}
