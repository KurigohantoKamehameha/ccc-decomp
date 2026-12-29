#include "game/layout_funcs.h"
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

void Poem_UpdateLight(Poem *poem)
{
    if (Layout_GetFrame(&poem->poem) % 5 == 0) {
        LayoutColor r;
        Effect *effect;
        r = Layout_GetPartColorNamed(&poem->poem, "light");
        if (r.a && (effect = EffectSystem_Create(0x2032230, 1))) {
            effect->flags |= 0x4000;
            effect->updateCallback = EffectFollow_Update;
            effect->updateArg = poem;
            effect->drawCallback = EffectFollow_Init;
            effect->drawArg = (int)poem;
            effect->callbackFlags |= g_EffectCallbackAfterFlag;
        }
    }
}
}
