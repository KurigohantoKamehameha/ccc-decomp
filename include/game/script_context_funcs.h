#ifndef GAME_SCRIPT_CONTEXT_FUNCS_H
#define GAME_SCRIPT_CONTEXT_FUNCS_H

struct Actor;

extern "C" {
void *ScriptContext_GetVarPtr(void *self, int type, int index);
int ScriptContext_GetVarPtrStub(void);
void ScriptContext_SetActor(Actor *actor);
}

#endif
