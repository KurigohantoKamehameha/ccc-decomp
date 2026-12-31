#include "game/addr.h"
#include "game/script_task.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/mem_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_task_funcs.h"
#include "game/script_task_globals.h"
#include "game/script_task_list_funcs.h"
#include "game/script_task_list_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern int g_NextScriptTaskId;
extern char g_ScriptTaskListDtorRecord[];
extern void *__vec_new(void *, int, int, void *);
extern int __record_needed_destruction(void *);
}

ScriptTask *ScriptTask_FindById(int id)
{
    ScriptTask *task;
    ScriptTaskLink *node = (ScriptTaskLink *)g_ScriptTaskList.link.next;

    if (id == -1) {
        if (node)
            return node->task;
        return 0;
    }
    while (node) {
        task = node->task;
        node = (ScriptTaskLink *)node->link.next;
        if (task->id == id)
            return task;
    }
    return 0;
}

int ScriptTask_NewId(void)
{
    int id;
    while (ScriptTask_FindById(g_NextScriptTaskId)) {
        g_NextScriptTaskId++;
        if (g_NextScriptTaskId == SCRIPT_TASK_MAX_ID)
            g_NextScriptTaskId = 0;
    }
    id = g_NextScriptTaskId;
    g_NextScriptTaskId++;
    if (g_NextScriptTaskId == SCRIPT_TASK_MAX_ID)
        g_NextScriptTaskId = 0;
    return id;
}

ScriptTask *ScriptTask_Init(ScriptTask *scriptTask)
{
    Task_Ctor((Task *)scriptTask, 0);
    scriptTask->vtable = ScriptTask_vtable;
    Script_Init(&scriptTask->script);
    ListLink_Init(&scriptTask->node);
    scriptTask->id = SCRIPT_TASK_MAX_ID;
    return scriptTask;
}

ScriptTask *ScriptTask_Ctor(ScriptTask *scriptTask, int varCount, int subCount, int taskCount)
{
    int i;
    int j;
    Task_Ctor((Task *)scriptTask, 0);
    scriptTask->vtable = ScriptTask_vtable;
    Script_Init(&scriptTask->script);
    ListLink_Init(&scriptTask->node);
    scriptTask->id = SCRIPT_TASK_MAX_ID;
    scriptTask->script.subCount = subCount;
    scriptTask->script.subs = (Script *)__vec_new(0, subCount, sizeof(Script), (void *)Script_Init);
    for (i = 0; i < scriptTask->script.subCount; i++) {
        scriptTask->script.subs[i].owner = &scriptTask->script;
        scriptTask->script.subs[i].base = scriptTask->script.base;
    }
    scriptTask->script.varCount = varCount;
    scriptTask->script.vars = (int *)Mem_NewArray(scriptTask->script.varCount * 4);
    memset(scriptTask->script.vars, 0, scriptTask->script.varCount * 4);
    scriptTask->script.taskCount = taskCount;
    scriptTask->script.tasks = (RenderTask *)__vec_new(0, taskCount, sizeof(RenderTask), 0);
    for (j = 0; j < scriptTask->script.taskCount; j++)
        RenderTask_Clear(&scriptTask->script.tasks[j]);
    return scriptTask;
}

void ScriptTask_Dtor(ScriptTask *scriptTask, unsigned int flags)
{
    ScriptTaskLink *node;

    if (scriptTask) {
        node = &scriptTask->node;
        scriptTask->vtable = ScriptTask_vtable;
        if (scriptTask->id != SCRIPT_TASK_MAX_ID)
            ListLink_Remove(&node->link);
        if (node)
            ListLink_Dtor((ListLink *)node, 0);
        Script_Dtor(&scriptTask->script, 2);
        Task_Dtor((Task *)scriptTask, 0);
        if (flags & 1)
            Mem_Free(scriptTask);
    }
}

int ScriptTask_LoadFile(ScriptTask *scriptTask, const char *path)
{
    if (!Script_LoadFile(&scriptTask->script, path))
        return -1;
    ListLink_InsertAfter(&g_ScriptTaskList.link, &scriptTask->node.link);
    scriptTask->node.task = scriptTask;
    scriptTask->id = ScriptTask_NewId();
    Task_AddChild(g_RootTask, (Task *)scriptTask);
    return scriptTask->id;
}

void ScriptTask_Release(ScriptTask *scriptTask)
{
    Script_Release(&scriptTask->script);
    scriptTask->done = 1;
}

int ScriptTask_HandleEvent(ScriptTask *scriptTask, int event)
{
    if (event != 0)
        return 0;
    if (!(scriptTask->script.flags & SCRIPT_STOP_ON_EVENT))
        return 0;
    scriptTask->done = 1;
    return 0;
}

void ScriptTask_Update(ScriptTask *scriptTask)
{
    if (!(scriptTask->script.flags & SCRIPT_PAUSED)) {
        Script_Update(&scriptTask->script, 1);
        if (scriptTask->script.flags & SCRIPT_FINISHED) {
            ListLink_Remove(&scriptTask->node.link);
            scriptTask->done = 1;
        }
    }
}

void ScriptTask_Draw(ScriptTask *scriptTask)
{
    Script *script = &scriptTask->script;
    int i;

    RenderTask_DrawAll((Addr)script);
    if (scriptTask->script.drawCode)
        Script_RunAt(script, scriptTask->script.drawCode);
    for (i = 0; i < scriptTask->script.subCount; i++) {
        if (scriptTask->script.subs[i].drawCode)
            // Original bug: runs the code of the sub script with the state of the main script.
            Script_RunAt(script, scriptTask->script.subs[i].drawCode);
    }
}

void ScriptTask_InitGlobal(void)
{
    ListLink_Init(&g_ScriptTaskList);
    __record_needed_destruction(g_ScriptTaskListDtorRecord);
}

void ScriptTaskList_Dtor(ScriptTaskLink *list, int flags)
{
    if (list) {
        ListLink_Dtor((ListLink *)list, 0);
        if (flags & 1)
            Mem_Free(list);
    }
}
