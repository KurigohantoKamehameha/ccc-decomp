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

void PoemTask_UpdateOpen(PoemTask *o)
{
    switch (o->step) {
    case 0:
        Layout_Setup(&o->layout, 0x410, 0x41A, 0x18F, 1, 1);
        Layout_PlayMotion(&o->layout, 0, 1, 0);
        EffectFollow_SetTarget(o->lightSource);
        PoemTask_SetPhase(o->state, 1);
        break;
    case 1:
        PoemTask_SpawnLight(o);
        if (Layout_IsMotionStop(&o->layout) == 1)
            PoemTask_SetPhase(o->state, 2);
        break;
    case 2:
        EffectFollow_ClearTarget();
        PoemTask_SetState(o->state, D_089BD5D8, 0);
        break;
    }
}
}
