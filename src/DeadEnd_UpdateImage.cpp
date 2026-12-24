#include "game/dead_end.h"

extern "C" {
extern int DeadEnd_Unload_method;
extern void DeadEnd_SetPhase(ScreenState *, int);
extern void DeadEnd_SetState(ScreenState *, void *, int);
extern int MenuInput_IsCirclePressed(int);
extern void DeadEnd_StartClose(DeadEnd *);

void DeadEnd_UpdateImage(DeadEnd *end)
{
    unsigned char *busy;
    switch (end->state.phase) {
    case 0:
        DeadEnd_SetPhase(&end->state, 1);
        end->alpha = 0;
        break;
    case 1:
        end->alpha += 0xFF / end->fadeFrames;
        end->alpha++;
        if (end->alpha >= 0xFF) {
            end->alpha = 0xFF;
            DeadEnd_SetPhase(&end->state, 2);
        }
        break;
    case 2:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(end);
        busy = &end->params.busy;
        if (!*busy)
            DeadEnd_SetPhase(&end->state, 3);
        break;
    case 3:
        end->alpha -= 0xFF / end->fadeFrames;
        if (end->alpha <= 0) {
            end->alpha = 0;
            DeadEnd_SetPhase(&end->state, 4);
        }
        break;
    case 4:
        DeadEnd_SetState(&end->state, &DeadEnd_Unload_method, 0);
        break;
    }
    signed char a = end->alpha & 0xFF;
    end->image.color = (a & 0xFF) << 24 | (end->image.color >> 16 & 0xFF) << 16 | (end->image.color >> 8 & 0xFF) << 8 |
                       (end->image.color & 0xFF);
}
}
