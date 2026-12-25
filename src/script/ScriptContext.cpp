#include "game/actor.h"
#include "game/script_context_funcs.h"
#include "game/script_context_globals.h"

typedef struct H H;

struct H {
    char pad[0xC];
    Actor *t;
    int a;
    int b;
};

extern void ScriptContext_SetActor(Actor *actor)
{
    if (!actor) {
        ((H *)&g_ScriptContext)->t = 0;
        ((H *)&g_ScriptContext)->a = 0;
        do {
            ((H *)&g_ScriptContext)->b = 0;
        } while (0);
        return;
    }
    ((H *)&g_ScriptContext)->t = actor;
    ((H *)&g_ScriptContext)->a = (int)actor->nearestTarget;
    ((H *)&g_ScriptContext)->b = (int)actor->leader;
}

int ScriptContext_GetVarPtrStub(void)
{
    return 0;
}
