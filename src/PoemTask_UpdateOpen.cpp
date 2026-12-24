#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/poem_task.h"

extern "C" {
extern char D_089BD5D8[1];
void Layout_Setup(Layout *, int, int, int, int, int);
void EffectFollow_SetTarget(void *);
void EffectFollow_ClearTarget(void);

void PoemTask_SpawnLight(PoemTask *);
void PoemTask_SetPhase(void *, int);
void PoemTask_SetState(void *, const char *, int);

void PoemTask_UpdateOpen(PoemTask *poemTask)
{
    switch (poemTask->step) {
    case 0:
        Layout_Setup(&poemTask->layout, 0x410, 0x41A, 0x18F, 1, 1);
        Layout_PlayMotion(&poemTask->layout, 0, 1, 0);
        EffectFollow_SetTarget(poemTask->lightSource);
        PoemTask_SetPhase(poemTask->state, 1);
        break;
    case 1:
        PoemTask_SpawnLight(poemTask);
        if (Layout_IsMotionStop(&poemTask->layout) == 1)
            PoemTask_SetPhase(poemTask->state, 2);
        break;
    case 2:
        EffectFollow_ClearTarget();
        PoemTask_SetState(poemTask->state, D_089BD5D8, 0);
        break;
    }
}
}
