#include "game/script.h"
#include "game/script_task.h"
#include "game/list_link_funcs.h"
#include "game/script_funcs.h"
#include "game/script_task_funcs.h"
extern "C" char g_ScriptTaskList[];
extern "C" int g_RootTask;

extern "C" int Task_AddChild(int, ScriptTask *);

int ScriptTask_LoadFile(ScriptTask *scriptTask, const char *path)
{
    int r0 = Script_LoadFile((Script *)((char *)scriptTask + 80), path);
    if (!(r0 != 0)) {
        return -1;
    }
    ListLink_InsertAfter((ListLink *)(&g_ScriptTaskList), (ListLink *)((char *)scriptTask + 304));
    scriptTask->linkTask = scriptTask;
    int r2 = ScriptTask_NewId();
    scriptTask->id = r2;
    Task_AddChild(g_RootTask, scriptTask);
    return scriptTask->id;
}
