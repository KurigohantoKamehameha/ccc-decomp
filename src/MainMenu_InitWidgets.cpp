#include "game/vec.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
void MainMenu_InitWidgets(Layout *widgets)
{
    int index = 0;
    Layout *widget = &widgets[index];
    do {
        Layout_Setup(widget, 0x40B, 0x40B, 0x137, 0, 0);
        Layout_PlayMotion(widget, 0, 1, 0);
        Layout_SetPriority(widget, 8);
        Vec2A position;
        position.x = (float)(rand() & -2048) * 2.2305175662041e-07f;
        position.y = (float)(rand() & -2048) * 1.1129304766655e-07f;
        widget->pos = position;
        ++index;
        ++widget;
    } while (index < 3);
}
}
