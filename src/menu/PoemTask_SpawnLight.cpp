#include "game/effect.h"
#include "game/poem_task.h"
#include "game/layout.h"
#include "game/effect_system_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/effect_globals.h"
#include "game/poem_task_globals.h"

extern "C" char EffectFollow_Init[];

extern "C" char EffectFollow_Update[];

extern "C" {
struct R {
    char a, b, c;
    unsigned char ok;
};

int Layout_GetFrame(Layout *);
struct R Layout_GetPartColorNamed(Layout *, char *);

void PoemTask_SpawnLight(PoemTask *poemTask)
{
    if (Layout_GetFrame(&poemTask->layout) % 2 == 0) {
        struct R r;
        Effect *effect;
        r = Layout_GetPartColorNamed(&poemTask->layout, "light");
        if (r.ok && (effect = EffectSystem_Create(0x20C8032, 1))) {
            effect->flags |= 0x4000;
            effect->updateCallback = EffectFollow_Update;
            effect->updateArg = poemTask;
            effect->drawCallback = EffectFollow_Init;
            effect->drawArg = (int)poemTask;
            effect->callbackFlags |= g_EffectCallbackAfterFlag;
        }
    }
}
}
