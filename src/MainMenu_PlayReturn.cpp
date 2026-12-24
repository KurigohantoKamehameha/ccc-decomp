#include "game/layout.h"
#include "game/main_menu.h"

extern "C" {
extern void Layout_PlayMotion(Layout *, int, int, int);
extern void Layout_ResetParts(Layout *);
extern void Layout_ClearFade(Layout *);

void MainMenu_PlayReturn(MainMenu *menu)
{
    int motion = 2;
    switch (menu->selection) {
    case 0:
        motion = 2;
        break;
    case 1:
        motion = 3;
        break;
    case 2:
        motion = 4;
        break;
    case 3:
        motion = 5;
        break;
    case 4:
        motion = 6;
        break;
    }
    Layout_PlayMotion(&menu->mainLayout, motion, 1, 0);
    Layout_ResetParts(&menu->mainLayout);
    Layout_ClearFade(&menu->textLayout);
    Layout_PlayMotion(&menu->textLayout, 1, 1, 0);
}
}
