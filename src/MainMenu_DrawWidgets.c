#include "game/layout.h"

extern void Layout_Draw(Layout *);

void MainMenu_DrawWidgets(Layout *widgets)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_Draw(&widgets[i]);
}
