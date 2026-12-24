#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/script_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
void *__vec_new(void *p, int n, int size, void *ctor);
void __vec_delete(void *p, int n, int size, void *dtor, int del, int x);
int ScriptOp_RenderTaskStub2(...);
int ScriptOp_RenderTaskStub5(...);
void TexBank_New(int a, int b);
#define SKIP_STR(o)                                                                                                    \
    do {                                                                                                               \
        int *p_ = s->pc;                                                                                               \
        int n_ = strlen((const char *)(p_ + (o))) + 1;                                                                 \
        s->pc = (int *)((char *)p_ + ((((n_ + 3) & ~3) / 4) * sizeof(int) + (o) * sizeof(int)));                       \
    } while (0)

int *ScriptOp_RenderTask(Script *s)
{
    int *a;
    int *b;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i;
        s->owner->taskCount = Script_Arg(s, s->pc[1]);
        s->owner->tasks = (RenderTask *)__vec_new(0, s->owner->taskCount, sizeof(RenderTask), 0);
        for (i = 0; i < s->owner->taskCount; i++)
            RenderTask_Clear(&((RenderTask *)s->owner->tasks)[i]);
        s->pc += 2;
        break;
    }
    case 1:
        if ((RenderTask *)s->owner->tasks) {
            if (!(s->flags & 0x20))
                __vec_delete(((RenderTask *)s->owner->tasks), -1, sizeof(RenderTask), 0, 1, 0);
            s->owner->tasks = 0;
            s->owner->taskCount = 0;
        }
        s->pc += 1;
        break;
    case 2: {
        int x = Script_Arg(s, s->pc[1]);
        ScriptOp_RenderTaskStub2(s->pc + 2, x);
    }
        SKIP_STR(2);
        break;
    case 3:
        TexBank_Free(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 4: {
        int x = Script_Arg(s, s->pc[1]);
        int y = Script_Arg(s, s->pc[2]);
        TexBank_New(x, y);
        s->pc += 3;
        break;
    }
    case 5: {
        int x = Script_Arg(s, s->pc[1]);
        int y = Script_Arg(s, s->pc[2]);
        ScriptOp_RenderTaskStub5(x, s->pc + 3, y);
    }
        SKIP_STR(3);
        break;
    case 6: {
        int x = Script_Arg(s, s->pc[1]);
        TexBank_Load((void *)(const char *)(s->pc + 2), x, 0);
        SKIP_STR(2);
        break;
    }
    case 7:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (*a == 0) {
            s->owner->tasks = (RenderTask *)*a;
            s->owner->taskCount = *b;
            s->flags |= 0x20;
            s->res = 1;
            s->res2 = 1;
        } else {
            int i;
            s->owner->taskCount = Script_Arg(s, s->pc[1]);
            s->owner->tasks = (RenderTask *)__vec_new(0, s->owner->taskCount, sizeof(RenderTask), 0);
            for (i = 0; i < s->owner->taskCount; i++)
                RenderTask_Clear(&((RenderTask *)s->owner->tasks)[i]);
            s->res = 0;
            s->res2 = 0;
        }
        s->pc += 1;
        break;
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        int z = Script_Arg(s, s->pc[4]);
        ((RenderTask *)s->owner->tasks)[i].frame = x;
        ((RenderTask *)s->owner->tasks)[i].blend = y;
        ((RenderTask *)s->owner->tasks)[i].priority = z;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 5;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        RenderTask_Clear(&((RenderTask *)s->owner->tasks)[i]);
    }
        s->pc += 2;
        break;
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].frame = x;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].blend = x;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 3;
        break;
    }
    case 14: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].priority = x;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 3;
        break;
    }
    case 15: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].flip = x;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 3;
        break;
    }
    case 16: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].parent = x;
        ((RenderTask *)s->owner->tasks)[i].f18 = y;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 4;
        break;
    }
    case 17: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].flags |= x;
        s->pc += 3;
        break;
    }
    case 18:
        PrimFilter_SetFlags(1);
        s->pc += 1;
        break;
    case 19: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].frame = ((((RenderTask *)s->owner->tasks)[i].frame >> 16) << 16) | x;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        s->pc += 3;
        break;
    }
    case 20:
        PrimFilter_SetFlags(2);
        s->pc += 1;
        break;
    case 21:
        PrimFilter_SetFlags(4);
        s->pc += 1;
        break;
    case 22:
        PrimFilter_ClearFlags(4);
        s->pc += 1;
        break;
    }
    return s->pc;
}
}
