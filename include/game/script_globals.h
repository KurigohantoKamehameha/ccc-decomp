#ifndef GAME_SCRIPT_GLOBALS_H
#define GAME_SCRIPT_GLOBALS_H

#include "game/ref.h"

typedef struct Script Script;

typedef void *(*ScriptMemRefHandler)(Script *script, int type, int offset);
typedef int *(*ScriptOpFunc)(Script *script);

#ifdef __cplusplus
extern "C" {
#endif
extern REF_OF(ScriptMemRefHandler) g_ScriptMemRefHandler;
extern REF_OF(ScriptOpFunc) g_ScriptOpGroups[256];
#ifdef __cplusplus
}
#endif

#endif
