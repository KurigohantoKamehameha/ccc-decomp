#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "game/script_state.h"

#ifdef __cplusplus
extern "C" {
#endif

Script *Script_Init(Script *s);
int Script_LoadFile(Script *s, const char *path);
void Script_PrepareSub(Script *s, int offset);
void Script_StopSub(Script *s, int index);
void Script_UpdateSub(Script *s, int index);
void Script_Run(Script *s);
int *Script_RunAt(Script *s, int *pc);
int Script_Update(Script *s, int updateTasks);
int Script_Arg(Script *s, int value);
void *Script_MemRef(Script *s, int kind, int offset);
int *Script_ReadOperand(Script *s, int *pc, int **out);
int *Script_ReadOpOperand(Script *s, int *pc, int **out);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);

#ifdef __cplusplus
}
#endif

#endif
