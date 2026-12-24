#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/event_ui_funcs.h"
#include "game/menu_input_funcs.h"

extern "C" {
extern int DeadEnd_Unload_method;
extern void DeadEnd_SetState(ScreenState *, void *, int);

void DeadEnd_UpdateEventUi(DeadEnd *end)
{
    unsigned char *busy;
    void *o;
    switch (end->state.phase) {
    case 0:
        EventUI_Open(0, 0);
        o = (void *)EventUI_Get();
        if (o)
            EventUI_SetMotion((EventUI *)o, 4, 0);
        DeadEnd_SetPhase(&end->state, 1);
        end->alpha = 0;
        break;
    case 1:
        if (EventUI_Get()) {
            if (EventUI_IsReady())
                DeadEnd_SetPhase(&end->state, 2);
        } else {
            DeadEnd_SetPhase(&end->state, 2);
        }
        break;
    case 2:
        end->alpha += 0xFF / end->fadeFrames;
        end->alpha++;
        if (end->alpha >= 0xFF) {
            end->alpha = 0xFF;
            DeadEnd_SetPhase(&end->state, 3);
        }
        break;
    case 3:
        if (MenuInput_IsCirclePressed(-1))
            DeadEnd_StartClose(end);
        busy = &end->params.busy;
        if (!*busy)
            DeadEnd_SetPhase(&end->state, 4);
        break;
    case 4:
        end->alpha -= 0xFF / end->fadeFrames;
        if (end->alpha <= 0) {
            end->alpha = 0;
            DeadEnd_SetPhase(&end->state, 5);
        }
        break;
    case 5:
        EventUI_Close();
        DeadEnd_SetState(&end->state, &DeadEnd_Unload_method, 0);
        break;
    }
    signed char a = end->alpha & 0xFF;
    end->image.color = (a & 0xFF) << 24 | (end->image.color >> 16 & 0xFF) << 16 | (end->image.color >> 8 & 0xFF) << 8 |
                       (end->image.color & 0xFF);
}
}
