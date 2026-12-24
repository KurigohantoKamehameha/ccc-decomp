#include "game/screen_state.h"
#include "game/layout.h"
#include "game/poem_task.h"
#include "game/effect_follow_funcs.h"
#include "game/layout_funcs.h"
#include "game/poem_task_funcs.h"

extern "C" {
extern const ScreenStateFunc D_089BD5D8;

void PoemTask_UpdateOpen(PoemTask *poemTask)
{
    switch (poemTask->step) {
    case 0:
        Layout_Setup(&poemTask->layout, 0x410, 0x41A, 0x18F, 1, 1);
        Layout_PlayMotion(&poemTask->layout, 0, 1, 0);
        EffectFollow_SetTarget((int)poemTask->lightSource);
        PoemTask_SetPhase((PoemTask *)poemTask->state, 1);
        break;
    case 1:
        PoemTask_SpawnLight(poemTask);
        if (Layout_IsMotionStop(&poemTask->layout) == 1)
            PoemTask_SetPhase((PoemTask *)poemTask->state, 2);
        break;
    case 2:
        EffectFollow_ClearTarget();
        PoemTask_SetState((ScreenState *)poemTask->state, D_089BD5D8, 0);
        break;
    }
}
}
