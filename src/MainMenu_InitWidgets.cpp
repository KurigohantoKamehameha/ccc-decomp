#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" {
extern int rand(void);
extern void Layout_Setup(Layout *, int, int, int, unsigned char, unsigned char);
extern void Layout_SetPriority(Layout *, unsigned int);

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
