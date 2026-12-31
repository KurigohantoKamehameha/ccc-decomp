#ifndef GAME_SCRIPT_FUNCS_H
#define GAME_SCRIPT_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/script_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int Script_Arg(Script *script, int value);
int Script_AttachFile(Script *script, int *header);
void Script_Dtor(Script *script, int flags);
Addr Script_GetCodeAddr(Script *script, int offset);
Script *Script_Init(Script *script);
int Script_LoadFile(Script *script, const char *path);
void *Script_MemRef(Script *script, int type, int offset);
void Script_PrepareSub(Script *script, Addr offset);
void Script_PrepareSubAt(Script *script, int index, int offset);
int *Script_ReadOpOperand(Script *script, int *pc, int **out);
int *Script_ReadOpOperands2(Script *script, int *pc, int **first, int **second);
int *Script_ReadOperand(Script *script, int *pc, int **out);
void Script_Release(Script *script);
void Script_RunExit(Script *script);
int *Script_RunAt(Script *script, int *pc);
void Script_SetMemRefHandler(ScriptMemRefHandler handler);
void Script_StopSub(Script *script, int index);
int Script_Update(Script *script, int updateTasks);
void Script_UpdateSub(Script *script, int index);
int Script_VarIndex(Script *script, int value);
#ifdef __cplusplus
}
#endif

#endif
