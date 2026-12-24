extern "C" {
#include "game/actor.h"
#include "game/script_context_funcs.h"

typedef struct H H;

struct H {
    char pad[0xC];
    Actor *t;
    int a;
    int b;
};
extern struct H g_ScriptContext;

extern void ScriptContext_SetActor(Actor *actor)
{
    if (!actor) {
        g_ScriptContext.t = 0;
        g_ScriptContext.a = 0;
        do {
            g_ScriptContext.b = 0;
        } while (0);
        return;
    }
    g_ScriptContext.t = actor;
    g_ScriptContext.a = (int)actor->nearestTarget;
    g_ScriptContext.b = (int)actor->leader;
}
}
