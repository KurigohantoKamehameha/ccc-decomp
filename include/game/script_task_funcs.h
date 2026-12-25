#ifndef GAME_SCRIPT_TASK_FUNCS_H
#define GAME_SCRIPT_TASK_FUNCS_H

typedef struct ScriptTask ScriptTask;

#ifdef __cplusplus
extern "C" {
#endif
ScriptTask *ScriptTask_Ctor(ScriptTask *scriptTask, int varCount, int subCount, int taskCount);
void ScriptTask_Dtor(ScriptTask *scriptTask, unsigned int flags);
ScriptTask *ScriptTask_FindById(int id);
int ScriptTask_HandleEvent(ScriptTask *scriptTask, int event);
ScriptTask *ScriptTask_Init(ScriptTask *scriptTask);
void ScriptTask_InitGlobal(void);
int ScriptTask_LoadFile(ScriptTask *scriptTask, const char *path);
int ScriptTask_NewId(void);
void ScriptTask_Release(ScriptTask *scriptTask);
void ScriptTask_RunAt(ScriptTask *scriptTask);
void ScriptTask_Update(ScriptTask *scriptTask);
#ifdef __cplusplus
}
#endif

#endif
