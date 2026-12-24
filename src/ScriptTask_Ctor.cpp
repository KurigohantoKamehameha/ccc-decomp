#include "game/script.h"
#include "game/script_task.h"
#include "game/render_task_funcs.h"
#include "game/script_task_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"
#include "game/list_link_funcs.h"
#include "game/libc_funcs.h"
#include "game/task_funcs.h"
#include "game/script_task_globals.h"

extern "C" {
typedef struct Scr {
    char pad[0x44];
    int owner;
    char pad2[0xD4 - 0x48];
    void *parent;
    char pad3[0xE0 - 0xD8];
} Scr;

typedef struct Task {
    char d[0x1E0];
} Task;

extern void *__vec_new(void *, int, int, void *);

ScriptTask *ScriptTask_Ctor(ScriptTask *scriptTask, int count, int nscr, int ntask)
{
    int i;
    int j;
    Task_Ctor((Task *)scriptTask, 0);
    scriptTask->vtable = ScriptTask_vtable;
    Script_Init((Script *)scriptTask->script);
    ListLink_Init(scriptTask->link);
    scriptTask->id = 0x100;
    scriptTask->scriptCount = nscr;
    scriptTask->scripts = __vec_new(0, nscr, sizeof(Scr), Script_Init);
    for (i = 0; i < scriptTask->scriptCount; i++) {
        ((Scr *)scriptTask->scripts)[i].parent = scriptTask->script;
        ((Scr *)scriptTask->scripts)[i].owner = scriptTask->owner;
    }
    scriptTask->varCount = count;
    scriptTask->vars = Mem_NewArray(scriptTask->varCount * 4);
    memset(scriptTask->vars, 0, scriptTask->varCount * 4);
    scriptTask->taskCount = ntask;
    scriptTask->tasks = __vec_new(0, ntask, sizeof(Task), 0);
    for (j = 0; j < scriptTask->taskCount; j++)
        RenderTask_Clear(&((Task *)scriptTask->tasks)[j]);
    return scriptTask;
}
}
