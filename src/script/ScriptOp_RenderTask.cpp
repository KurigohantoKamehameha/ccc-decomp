#include "game/script.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/libc_funcs.h"
#include "game/script_op_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
void *__vec_new(void *p, int n, int size, void *ctor);
void __vec_delete(void *p, int n, int size, void *dtor, int del, int x);
#define SKIP_STR(o)                                                                                                    \
    do {                                                                                                               \
        int *p_ = script->pc;                                                                                          \
        int n_ = strlen((const char *)(p_ + (o))) + 1;                                                                 \
        script->pc = AFTER_STRING(p_, n_, o);                                                                          \
    } while (0)

int *ScriptOp_RenderTask(Script *script)
{
    int *a;
    int *b;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i;
        script->owner->taskCount = Script_Arg(script, script->pc[1]);
        script->owner->tasks = (RenderTask *)__vec_new(0, script->owner->taskCount, sizeof(RenderTask), 0);
        for (i = 0; i < script->owner->taskCount; i++)
            RenderTask_Clear(&((RenderTask *)script->owner->tasks)[i]);
        script->pc += 2;
        break;
    }
    case 1:
        if ((RenderTask *)script->owner->tasks) {
            if (!(script->flags & SCRIPT_KEEP_TASKS))
                __vec_delete(((RenderTask *)script->owner->tasks), -1, sizeof(RenderTask), 0, 1, 0);
            script->owner->tasks = 0;
            script->owner->taskCount = 0;
        }
        script->pc += 1;
        break;
    case 2: {
        int x = Script_Arg(script, script->pc[1]);
        ScriptOp_RenderTaskStub2((script->pc + 2), x);
    }
        SKIP_STR(2);
        break;
    case 3:
        TexBank_Free(Script_Arg(script, script->pc[1]));
        script->pc += 2;
        break;
    case 4: {
        int x = Script_Arg(script, script->pc[1]);
        int y = Script_Arg(script, script->pc[2]);
        TexBank_New(x, y);
        script->pc += 3;
        break;
    }
    case 5: {
        int x = Script_Arg(script, script->pc[1]);
        int y = Script_Arg(script, script->pc[2]);
        ScriptOp_RenderTaskStub5(x, (script->pc + 3), y);
    }
        SKIP_STR(3);
        break;
    case 6: {
        int x = Script_Arg(script, script->pc[1]);
        TexBank_Load((char *)(void *)(const char *)(script->pc + 2), x, 0);
        SKIP_STR(2);
        break;
    }
    case 7:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (*a == 0) {
            script->owner->tasks = (RenderTask *)*a;
            script->owner->taskCount = *b;
            script->flags |= 0x20;
            script->res = 1;
            script->res2 = 1;
        } else {
            int i;
            script->owner->taskCount = Script_Arg(script, script->pc[1]);
            script->owner->tasks = (RenderTask *)__vec_new(0, script->owner->taskCount, sizeof(RenderTask), 0);
            for (i = 0; i < script->owner->taskCount; i++)
                RenderTask_Clear(&((RenderTask *)script->owner->tasks)[i]);
            script->res = 0;
            script->res2 = 0;
        }
        script->pc += 1;
        break;
    case 10: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        int y = Script_Arg(script, script->pc[3]);
        int z = Script_Arg(script, script->pc[4]);
        ((RenderTask *)script->owner->tasks)[i].frame = x;
        ((RenderTask *)script->owner->tasks)[i].blend = y;
        ((RenderTask *)script->owner->tasks)[i].priority = z;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 5;
        break;
    }
    case 11: {
        int i = Script_Arg(script, script->pc[1]);
        RenderTask_Clear(&((RenderTask *)script->owner->tasks)[i]);
    }
        script->pc += 2;
        break;
    case 12: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        ((RenderTask *)script->owner->tasks)[i].frame = x;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        ((RenderTask *)script->owner->tasks)[i].blend = x;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 3;
        break;
    }
    case 14: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        ((RenderTask *)script->owner->tasks)[i].priority = x;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 3;
        break;
    }
    case 15: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        ((RenderTask *)script->owner->tasks)[i].flip = x;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 3;
        break;
    }
    case 16: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        int y = Script_Arg(script, script->pc[3]);
        ((RenderTask *)script->owner->tasks)[i].parent = x;
        ((RenderTask *)script->owner->tasks)[i].f18 = y;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 4;
        break;
    }
    case 17: {
        int i = Script_Arg(script, script->pc[1]);
        unsigned int x = Script_Arg(script, script->pc[2]);
        ((RenderTask *)script->owner->tasks)[i].flags |= x;
        script->pc += 3;
        break;
    }
    case 18:
        PrimFilter_SetFlags(1);
        script->pc += 1;
        break;
    case 19: {
        int i = Script_Arg(script, script->pc[1]);
        unsigned int x = Script_Arg(script, script->pc[2]);
        ((RenderTask *)script->owner->tasks)[i].frame =
            ((((RenderTask *)script->owner->tasks)[i].frame >> 16) << 16) | x;
        ((RenderTask *)script->owner->tasks)[i].flags |= 1;
        script->pc += 3;
        break;
    }
    case 20:
        PrimFilter_SetFlags(2);
        script->pc += 1;
        break;
    case 21:
        PrimFilter_SetFlags(4);
        script->pc += 1;
        break;
    case 22:
        PrimFilter_ClearFlags(4);
        script->pc += 1;
        break;
    }
    return script->pc;
}
}
