#ifndef GAME_SCRIPT_TASK_FUNCS_H
#define GAME_SCRIPT_TASK_FUNCS_H

typedef struct ScriptTask ScriptTask;

#ifdef __cplusplus
extern "C" {
#endif
ScriptTask *ScriptTask_Ctor(ScriptTask *scriptTask, int count, int nscr, int ntask);
void ScriptTask_Dtor(int param_1, unsigned int param_2);
void *ScriptTask_FindById(int arg0);
int ScriptTask_HandleEvent(void *p0Arg, int p1);
void *ScriptTask_Init(ScriptTask *scriptTask);
void ScriptTask_InitGlobal(void);
int ScriptTask_LoadFile(ScriptTask *scriptTask, const char *path);
int ScriptTask_NewId(void);
void ScriptTask_Release(ScriptTask *scriptTask);
void ScriptTask_RunAt(void *arg0);
void ScriptTask_Update(void *p0);
#ifdef __cplusplus
}
#endif

#endif
