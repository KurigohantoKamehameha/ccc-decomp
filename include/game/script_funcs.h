#ifndef GAME_SCRIPT_FUNCS_H
#define GAME_SCRIPT_FUNCS_H

typedef struct Script Script;

#ifdef __cplusplus
extern "C" {
#endif
int Script_Arg(Script *s, int value);
int Script_AttachFile(Script *script, int *tArg);
void Script_Dtor(int p0, int p1);
int Script_GetCodeAddr(Script *script, int p1);
Script *Script_Init(Script *s);
int Script_LoadFile(Script *s, const char *path);
void *Script_MemRef(Script *s, int kind, int offset);
void Script_PrepareSub(Script *s, int offset);
void Script_PrepareSubAt(Script *script, int i, int d);
int *Script_ReadOpOperand(Script *s, int *pc, int **out);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
int *Script_ReadOperand(Script *s, int *pc, int **out);
void Script_Release(Script *o);
void Script_Run(Script *s);
int *Script_RunAt(Script *s, int *pc);
void Script_SetMemRefHandler(int x);
void Script_StopSub(Script *s, int index);
int Script_Update(Script *s, int updateTasks);
void Script_UpdateSub(Script *s, int index);
int Script_VarIndex(Script *script, int i);
#ifdef __cplusplus
}
#endif

#endif
