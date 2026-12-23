#include "game/layout.h"

typedef struct { char p[0x120]; Layout a; Layout b; char q[0x2AC]; int page; } S;
extern void Layout_PlayMotion(Layout *, int, int, int);
extern void Layout_ResetParts(Layout *);
extern void Layout_ClearFade(Layout *);
void MainMenu_PlayReturn(S *s)
{
    int motion = 2;
    switch (s->page) {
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
    Layout_PlayMotion(&s->a, motion, 1, 0);
    Layout_ResetParts(&s->a);
    Layout_ClearFade(&s->b);
    Layout_PlayMotion(&s->b, 1, 1, 0);
}
