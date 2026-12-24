#include "game/effect.h"
#include "game/poem_task.h"
#include "game/layout.h"
#include "game/effect_system_funcs.h"
#include "game/poem_task_funcs.h"

extern "C" {
struct R {
    char a, b, c;
    unsigned char ok;
};

extern char D_089BD5E8[1];
extern unsigned short g_EffectCallbackAfterFlag;
extern char EffectFollow_Update[], EffectFollow_Init[];
int Layout_GetFrame(Layout *);
struct R Layout_GetPartColorNamed(Layout *, char *);

void PoemTask_SpawnLight(PoemTask *poemTask)
{
    if (Layout_GetFrame(&poemTask->layout) % 2 == 0) {
        struct R r;
        Effect *t;
        r = Layout_GetPartColorNamed(&poemTask->layout, D_089BD5E8);
        if (r.ok && (t = EffectSystem_Create(0x20C8032, 1))) {
            t->flags |= 0x4000;
            t->updateCallback = EffectFollow_Update;
            t->updateArg = poemTask;
            t->drawCallback = EffectFollow_Init;
            t->drawArg = (int)poemTask;
            t->callbackFlags |= g_EffectCallbackAfterFlag;
        }
    }
}
}
