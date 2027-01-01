#include "game/addr.h"
#include "game/script.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/prim_filter.h"
#include "game/prim_filter_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/libc_funcs.h"
#include "game/script_op_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/force_inline.h"

extern "C" {
void *__vec_new(void *p, int n, int size, void *ctor);
void __vec_delete(void *p, int n, int size, void *dtor, int del, int x);
}

FORCE_INLINE void SkipStringAt(Script *script, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + words)) + 1;
    script->pc = AFTER_STRING(pc, size, words);
}

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void MakeTasks(Script *script)
{
    script->owner->taskCount = Script_Arg(script, script->pc[1]);
    script->owner->tasks = (RenderTask *)__vec_new(0, script->owner->taskCount, sizeof(RenderTask), 0);
    for (int i = 0; i < script->owner->taskCount; i++)
        RenderTask_Clear(&script->owner->tasks[i]);
}

FORCE_INLINE void NewTasks(Script *script)
{
    MakeTasks(script);
    script->pc += 2;
}

FORCE_INLINE void FreeTasks(Script *script)
{
    if (script->owner->tasks) {
        if (!(script->flags & SCRIPT_KEEP_TASKS))
            __vec_delete(script->owner->tasks, -1, sizeof(RenderTask), 0, 1, 0);
        script->owner->tasks = 0;
        script->owner->taskCount = 0;
    }
    script->pc += 1;
}

FORCE_INLINE void RunRenderTask2(Script *script)
{
    int id = Script_Arg(script, script->pc[1]);
    ScriptOp_RenderTaskStub2(script->pc + 2, id);
    SkipStringAt(script, 2);
}

FORCE_INLINE void FreeTexture(Script *script)
{
    TexBank_Free(Script_Arg(script, script->pc[1]));
    script->pc += 2;
}

FORCE_INLINE void NewTexture(Script *script)
{
    int id = Script_Arg(script, script->pc[1]);
    int count = Script_Arg(script, script->pc[2]);
    TexBank_New(id, count);
    script->pc += 3;
}

FORCE_INLINE void RunRenderTask5(Script *script)
{
    int first = Script_Arg(script, script->pc[1]);
    int second = Script_Arg(script, script->pc[2]);
    ScriptOp_RenderTaskStub5(first, script->pc + 3, second);
    SkipStringAt(script, 3);
}

FORCE_INLINE void LoadTexture(Script *script)
{
    int id = Script_Arg(script, script->pc[1]);
    TexBank_Load((char *)(script->pc + 2), id, 0);
    SkipStringAt(script, 2);
}

FORCE_INLINE void ShareTasks(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    // The original shares only an empty list; the same case for variables tests for not zero.
    if (*a == 0) {
        script->owner->tasks = (RenderTask *)AS_POINTER(*a);
        script->owner->taskCount = *b;
        script->flags |= SCRIPT_KEEP_TASKS;
        SetResult(script, 1);
    } else {
        MakeTasks(script);
        SetResult(script, 0);
    }
    script->pc += 1;
}

FORCE_INLINE void ShowTask(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int frame = Script_Arg(script, script->pc[2]);
    int blend = Script_Arg(script, script->pc[3]);
    int priority = Script_Arg(script, script->pc[4]);
    script->owner->tasks[i].frame = frame;
    script->owner->tasks[i].blend = blend;
    script->owner->tasks[i].priority = priority;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 5;
}

FORCE_INLINE void ClearTask(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    RenderTask_Clear(&script->owner->tasks[i]);
    script->pc += 2;
}

FORCE_INLINE void SetTaskFrame(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int frame = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].frame = frame;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 3;
}

FORCE_INLINE void SetTaskBlend(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int blend = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].blend = blend;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 3;
}

FORCE_INLINE void SetTaskPriority(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int priority = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].priority = priority;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 3;
}

FORCE_INLINE void SetTaskFlip(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int flip = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].flip = flip;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 3;
}

FORCE_INLINE void SetTaskParent(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int parent = Script_Arg(script, script->pc[2]);
    int value = Script_Arg(script, script->pc[3]);
    script->owner->tasks[i].parent = parent;
    script->owner->tasks[i].f18 = value;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 4;
}

FORCE_INLINE void SetTaskFlags(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    unsigned int flags = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].flags |= flags;
    script->pc += 3;
}

FORCE_INLINE void SetTaskImage(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    unsigned int image = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].frame = ((script->owner->tasks[i].frame >> 16) << 16) | image;
    script->owner->tasks[i].flags |= RENDER_TASK_SHOWN;
    script->pc += 3;
}

int *ScriptOp_RenderTask(Script *script)
{
    int *a;
    int *b;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        NewTasks(script);
        break;
    case 1:
        FreeTasks(script);
        break;
    case 2:
        RunRenderTask2(script);
        break;
    case 3:
        FreeTexture(script);
        break;
    case 4:
        NewTexture(script);
        break;
    case 5:
        RunRenderTask5(script);
        break;
    case 6:
        LoadTexture(script);
        break;
    case 7:
        ShareTasks(script, a, b);
        break;
    case 10:
        ShowTask(script);
        break;
    case 11:
        ClearTask(script);
        break;
    case 12:
        SetTaskFrame(script);
        break;
    case 13:
        SetTaskBlend(script);
        break;
    case 14:
        SetTaskPriority(script);
        break;
    case 15:
        SetTaskFlip(script);
        break;
    case 16:
        SetTaskParent(script);
        break;
    case 17:
        SetTaskFlags(script);
        break;
    case 18:
        PrimFilter_SetFlags(PRIM_FILTER_BLUR_ONCE);
        script->pc += 1;
        break;
    case 19:
        SetTaskImage(script);
        break;
    case 20:
        PrimFilter_SetFlags(PRIM_FILTER_COPY_ONCE);
        script->pc += 1;
        break;
    case 21:
        PrimFilter_SetFlags(PRIM_FILTER_BLUR);
        script->pc += 1;
        break;
    case 22:
        PrimFilter_ClearFlags(PRIM_FILTER_BLUR);
        script->pc += 1;
        break;
    }
    return script->pc;
}
