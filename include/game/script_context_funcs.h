#ifndef GAME_SCRIPT_CONTEXT_FUNCS_H
#define GAME_SCRIPT_CONTEXT_FUNCS_H

#include "game/addr.h"

typedef struct Actor Actor;
typedef struct Script Script;

#ifdef __cplusplus
extern "C" {
#endif
void *ScriptContext_GetVarPtr(Script *script, int type, int index);
Addr ScriptContext_GetVarPtrStub(void);
void ScriptContext_SetActor(Actor *actor);
#ifdef __cplusplus
}
#endif

#endif
