#ifndef GAME_SCRIPT_CONTEXT_FUNCS_H
#define GAME_SCRIPT_CONTEXT_FUNCS_H

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
void *ScriptContext_GetVarPtr(void *self, int type, int index);
int ScriptContext_GetVarPtrStub(void);
void ScriptContext_SetActor(Actor *actor);
#ifdef __cplusplus
}
#endif

#endif
