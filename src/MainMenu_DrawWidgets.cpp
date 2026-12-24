#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
void MainMenu_DrawWidgets(Layout *widgets)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_Draw(&widgets[i]);
}
}
