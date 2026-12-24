#include "game/layout.h"
#include "game/main_menu.h"
extern void Layout_PlayMotion(Layout *, int, int, int);
extern void Layout_ResetParts(Layout *);
extern void Layout_ClearFade(Layout *);
void MainMenu_PlayReturn(MainMenu *s)
{
    int motion = 2;
    switch (s->f48C) {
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
    Layout_PlayMotion(&s->mainLayout, motion, 1, 0);
    Layout_ResetParts(&s->mainLayout);
    Layout_ClearFade(&s->textLayout);
    Layout_PlayMotion(&s->textLayout, 1, 1, 0);
}
