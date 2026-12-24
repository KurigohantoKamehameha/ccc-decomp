#include "game/dead_end.h"

extern int DeadEnd_Unload_method;
extern void DeadEnd_SetPhase(StateProp *, int);
extern void DeadEnd_SetState(StateProp *, void *, int);
extern int MenuInput_IsCirclePressed(int);
extern void DeadEnd_StartClose(DeadEnd *);
void DeadEnd_UpdateImage(DeadEnd *s)
{
    unsigned char *busy;
    switch (s->state.phase) {
    case 0:
        DeadEnd_SetPhase(&s->state, 1);
        s->alpha = 0;
        break;
    case 1:
        s->alpha += 0xFF / s->fadeFrames;
        s->alpha++;
        if (s->alpha >= 0xFF) {
            s->alpha = 0xFF;
            DeadEnd_SetPhase(&s->state, 2);
        }
        break;
    case 2:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(s);
        busy = &s->params.busy;
        if (!*busy)
            DeadEnd_SetPhase(&s->state, 3);
        break;
    case 3:
        s->alpha -= 0xFF / s->fadeFrames;
        if (s->alpha <= 0) {
            s->alpha = 0;
            DeadEnd_SetPhase(&s->state, 4);
        }
        break;
    case 4:
        DeadEnd_SetState(&s->state, &DeadEnd_Unload_method, 0);
        break;
    }
    signed char a = s->alpha & 0xFF;
    s->image.color = (a & 0xFF) << 24 | (s->image.color >> 16 & 0xFF) << 16 | (s->image.color >> 8 & 0xFF) << 8 | (s->image.color & 0xFF);
}
