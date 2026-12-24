#include "game/actor.h"
#include "game/script.h"

extern "C" {
extern int g_ArrayHeaderSize;
void *BgField_GetDesign(void);
int DesignData_FindScriptMarker(void *, int);
Script *Field_GetScript(void);
void *Heap3_NewArrayTagged(unsigned int, int);
void Actor_SetAiState(Actor *, int);
Script *__vec_new(int, int, int, Script *(*)(Script *));
Script *func_0898854C(char *, int, int, Script *(*)(Script *), int);
}

inline Script *NewSubScripts(Actor *actor)
{
    Script *subs = 0;
    int count = actor->script2.subCount;
    int block = (int)Heap3_NewArrayTagged(count * sizeof(Script) + g_ArrayHeaderSize, 1);
    if (block) {
        int header = g_ArrayHeaderSize;
        subs = func_0898854C((char *)(block + header), count, sizeof(Script), Script_Init, 0);
    }
    return subs;
}

extern "C" void Actor_InitAiScript(Actor *actor)
{
    bool found = false;
    int marker = actor->scriptMarker, none = -1;
    Script *script = &actor->script2;
    if (marker != none && BgField_GetDesign() && DesignData_FindScriptMarker(BgField_GetDesign(), actor->scriptMarker)) {
        *script = *Field_GetScript();
        int *base = 0;
        base = (int *)actor->script2.base;
        actor->aiStates = (int)((char *)base + base[actor->scriptMarker + 2]);
        found = true;
    }
    if (!found) {
        *script = actor->script;
        actor->aiStates = (int)(actor->script2.base + *(int *)actor->aiStates);
    }
    actor->script2.exitCode = 0;
    actor->script2.owner = script;
    actor->script2.subCount = 1;
    if (actor->async)
        actor->script2.subs = NewSubScripts(actor);
    else
        actor->script2.subs = __vec_new(0, actor->script2.subCount, sizeof(Script), Script_Init);
    for (int i = 0; i < actor->script2.subCount; i++) {
        actor->script2.subs[i].owner = script;
        actor->script2.subs[i].base = actor->script2.base;
    }
    actor->script2.flags |= 0x40;
    actor->script2.flags |= 0x20;
    actor->script2.flags |= 2;
    Actor_SetAiState(actor, 0);
}
