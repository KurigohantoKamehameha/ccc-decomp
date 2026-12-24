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
    Layout_PlayMotion(&s->layout120, motion, 1, 0);
    Layout_ResetParts(&s->layout120);
    Layout_ClearFade(&s->layout180);
    Layout_PlayMotion(&s->layout180, 1, 1, 0);
}
