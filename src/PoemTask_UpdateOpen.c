#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
extern char D_089BD5D8[1];
void Layout_Setup(Layout *, int, int, int, int, int);
void EffectFollow_SetTarget(void *);
void EffectFollow_ClearTarget(void);
typedef struct O { char p[0x48]; char f48[8]; Layout lay; char fB0[0x10]; int state; } O;
void PoemTask_SpawnLight(O *);
void PoemTask_SetPhase(void *, int);
void PoemTask_SetState(void *, const char *, int);
void PoemTask_UpdateOpen(O *o)
{
    switch (o->state) {
    case 0:
        Layout_Setup(&o->lay, 0x410, 0x41A, 0x18F, 1, 1);
        Layout_PlayMotion(&o->lay, 0, 1, 0);
        EffectFollow_SetTarget(o->f48);
        PoemTask_SetPhase(o->fB0, 1);
        break;
    case 1:
        PoemTask_SpawnLight(o);
        if (Layout_IsMotionStop(&o->lay) == 1)
            PoemTask_SetPhase(o->fB0, 2);
        break;
    case 2:
        EffectFollow_ClearTarget();
        PoemTask_SetState(o->fB0, D_089BD5D8, 0);
        break;
    }
}
