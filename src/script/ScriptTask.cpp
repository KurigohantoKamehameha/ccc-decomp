#include "game/script_task.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/mem_funcs.h"
#include "game/render_task_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/script_task_funcs.h"
#include "game/script_task_globals.h"
#include "game/script_task_list_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern int D_08A2A250;
extern void *__vec_new(void *, int, int, void *);
extern char D_08A2A358[];
extern int __record_needed_destruction(void *);
}

int ScriptTask_NewId(void)
{
    int id;
    while (ScriptTask_FindById(D_08A2A250)) {
        D_08A2A250++;
        if (D_08A2A250 == 0x100)
            D_08A2A250 = 0;
    }
    id = D_08A2A250;
    D_08A2A250++;
    if (D_08A2A250 == 0x100)
        D_08A2A250 = 0;
    return id;
}

void *ScriptTask_Init(ScriptTask *scriptTask)
{
    Task_Ctor((Task *)scriptTask, 0);
    (*(int **)((char *)scriptTask + 0x44)) = (int *)&ScriptTask_vtable;
    Script_Init((Script *)(((void *)((signed char *)scriptTask + 0x50))));
    ListLink_Init(((void *)((signed char *)scriptTask + 0x130)));
    (*(int *)((char *)scriptTask + 0x48)) = 0x100;
    return scriptTask;
}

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

void ScriptTask_Dtor(int param_1, unsigned int param_2)
{
    int iVar1;

    if (param_1 != 0) {
        iVar1 = param_1 + 0x130;
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&ScriptTask_vtable;
        if (*(int *)(param_1 + 0x48) != 0x100) {
            ListLink_Remove((ListLink *)iVar1);
        }
        if (iVar1 != 0) {
            ListLink_Dtor((ObjFileEntry *)iVar1, 0);
        }
        Script_Dtor(param_1 + 0x50, 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
    return;
}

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
    Task_AddChild(g_RootTask, (Task *)scriptTask);
    return scriptTask->id;
}

void ScriptTask_Release(ScriptTask *scriptTask)
{
    Script_Release((Script *)((char *)scriptTask + 80));
    scriptTask->done = 0x1;
}

struct S1;

struct S1 {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x1B];
    int scriptFlags;
};

int ScriptTask_HandleEvent(void *p0Arg, int p1)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p1 != 0) {
        return 0;
    }
    if ((p0->scriptFlags & 0x80) == 0) {
        return 0;
    }
    p0->done = 0x1;
    return 0;
}

void ScriptTask_Update(void *p0)
{
    if (!((((S1 *)p0)->scriptFlags & 0x8) != 0)) {
        Script_Update((Script *)((int)(((char *)((S1 *)p0) + 80))), 0x1);
        if (!((((S1 *)p0)->scriptFlags & 0x1) == 0)) {
            ListLink_Remove((ListLink *)((char *)((S1 *)p0) + 304));
            ((S1 *)p0)->done = 0x1;
        }
    }
    return;
}

void ScriptTask_RunAt(void *arg0)
{
    int temp_a0;
    int temp_a0_2;
    int var_s2;
    int var_s3;
    void *temp_s1;

    temp_s1 = ((void *)((signed char *)arg0 + 0x50));
    RenderTask_DrawAll((int)temp_s1);
    temp_a0 = (*(int *)((char *)arg0 + 0x60));
    if (temp_a0 != 0) {
        Script_RunAt((Script *)temp_s1, (int *)temp_a0);
    }
    var_s3 = 0;
    var_s2 = 0;
    if (var_s3 < (*(int *)((char *)arg0 + 0xC8))) {
        do {
            temp_a0_2 = (*(int *)((char *)(((*(int *)((char *)arg0 + 0xCC)) + var_s2)) + 0x10));
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)temp_s1, (int *)temp_a0_2);
            }
            var_s3 += 1;
            var_s2 += 0xE0;
        } while (var_s3 < (*(int *)((char *)arg0 + 0xC8)));
    }
}

void ScriptTask_InitGlobal(void)
{
    ListLink_Init((&g_ScriptTaskList));
    __record_needed_destruction((&D_08A2A358));
}
