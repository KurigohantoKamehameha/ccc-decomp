#include "game/effect.h"
#include "game/poem.h"
#include "game/layout.h"
#include "game/effect_system_funcs.h"
#include "game/poem_funcs.h"
#include "game/effect_globals.h"
#include "game/poem_globals.h"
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

void Poem_UpdateLight(Poem *o)
{
    if (Layout_GetFrame(&o->poem) % 5 == 0) {
        struct R r;
        Effect *t;
        r = Layout_GetPartColorNamed(&o->poem, D_089BD554);
        if (r.ok && (t = EffectSystem_Create(0x2032230, 1))) {
            t->flags |= 0x4000;
            t->updateCallback = EffectFollow_Update;
            t->updateArg = o;
            t->drawCallback = EffectFollow_Init;
            t->drawArg = (int)o;
            t->callbackFlags |= g_EffectCallbackAfterFlag;
        }
    }
}
}
