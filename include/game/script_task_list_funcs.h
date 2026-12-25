#ifndef GAME_SCRIPT_TASK_LIST_FUNCS_H
#define GAME_SCRIPT_TASK_LIST_FUNCS_H

#include "game/script_task.h"

#ifdef __cplusplus
extern "C" {
#endif
void ScriptTaskList_Dtor(ScriptTaskLink *list, int flags);
#ifdef __cplusplus
}
#endif

#endif
