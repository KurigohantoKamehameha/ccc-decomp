#include "game/effect.h"
#include "game/poem.h"
#include "game/layout.h"

extern "C" {
struct R {
    char a, b, c;
    unsigned char ok;
};

extern char D_089BD554[1];
extern unsigned short g_EffectCallbackAfterFlag;
extern char EffectFollow_Update[], EffectFollow_Init[];
int Layout_GetFrame(Layout *);
struct R Layout_GetPartColorNamed(Layout *, char *);
Effect *EffectSystem_Create(int, int);

void Poem_UpdateLight(struct Poem *o)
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
