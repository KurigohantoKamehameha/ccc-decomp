#include "game/script.h"
#include "game/field_obj_globals.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/render_task_funcs.h"
#include "game/script_funcs.h"
#include "game/script_globals.h"
#include "game/script_state.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int (*g_ScriptOpGroups[])(Script *);
void __vec_delete(void *, int, int, void *, int, int);
}

int Script_GetCodeAddr(Script *script, int p1)
{
    return (((int)script->base) + p1);
}

void Script_SetMemRefHandler(int x)
{
    g_ScriptMemRefHandler = x;
}

typedef void *(*MemRefHook)(void *, int, int);

void *Script_MemRef(Script *s, int type, int off)
{
    char *base = 0;
    switch (type) {
    case 0:
        base = (char *)s + 0x50;
        break;
    case 1:
        base = ((char *)s->owner) + 0x50;
        break;
    default:
        if ((*(MemRefHook *)&g_ScriptMemRefHandler) != 0) {
            return (*(MemRefHook *)&g_ScriptMemRefHandler)(s, type, off);
        }
        break;
    }
    return base + off;
}

int *Script_ReadOpOperand(Script *s, int *pc, int **out)
{
    switch (pc[1]) {
    case 0:
    case 1:
        *out = &pc[2];
        break;
    case 2:
        *out = (int *)Script_MemRef(s, pc[2] >> 24, pc[2] & 0xFFFFFF);
        break;
    case 3:
        *out = &s->owner->vars[pc[2]];
        break;
    }
    return pc + 3;
}

int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b)
{
    switch (pc[1]) {
    case 0:
    case 1:
        *a = &pc[2];
        break;
    case 2:
        *a = (int *)Script_MemRef(s, pc[2] >> 24, pc[2] & 0xFFFFFF);
        break;
    case 3:
        *a = &s->owner->vars[pc[2]];
        break;
    }
    switch (pc[3]) {
    case 0:
    case 1:
        *b = &pc[4];
        break;
    case 2:
        *b = (int *)Script_MemRef(s, pc[4] >> 24, pc[4] & 0xFFFFFF);
        break;
    case 3:
        *b = &s->owner->vars[pc[4]];
        break;
    }
    return pc + 5;
}

int *Script_ReadOperand(Script *s, int *pc, int **out)
{
    switch (pc[0]) {
    case 0:
    case 1:
        *out = &pc[1];
        break;
    case 2:
        *out = (int *)Script_MemRef(s, pc[1] >> 24, pc[1] & 0xFFFFFF);
        break;
    case 3:
        *out = &s->owner->vars[pc[1]];
        break;
    }
    return pc + 2;
}

Script *Script_Init(Script *s)
{
    float identity[16];
    float *mtx;
    s->flags = 0;
    s->speed = 0x100;
    s->pc = 0;
    s->depth = 0;
    s->subCount = 0;
    s->varCount = 0;
    s->base = 0;
    s->vars = 0;
    s->subs = 0;
    s->tasks = 0;
    mtx = s->mtx;
    s->taskCount = 0;
    s->exitCode = 0;
    s->f10 = 0;
    s->frameCode = 0;
    s->owner = 0;
    s->file = 0;
    Vfpu_Mat4Identity(identity);
    memcpy(mtx, identity, 0x40);
    s->layer = 0;
    memset(s->regs, 0, 0x28);
    return s;
}

void Script_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Script_Release((Script *)p0);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
    return;
}

typedef struct TT TT;

struct TT {
    int a;
    int b;
};

extern int Script_AttachFile(Script *script, int *tArg)
{
    TT *t = (TT *)tArg;
    int *new_var2;
    volatile unsigned long new_var5;
    struct Script *new_var3;
    struct Script *new_var;
    struct Script *new_var4;
    int new_var6;
    script->owner = script;
    new_var = script;
    new_var->base = (char *)t;
    new_var2 = &t->a;
    new_var5 = 0;
    new_var3 = new_var;
    new_var6 = *new_var2;
    new_var3->pc = (int *)(new_var3->base - (-new_var6));
    new_var4 = new_var3;
    new_var4->exitCode = (int *)(new_var->base + t->b);
    new_var->frameCode = (int *)((new_var5, new_var5));
    new_var3->f10 = (int *)new_var5;
    return 1;
}

int Script_LoadFile(Script *s, const char *path)
{
    int *header;
    s->file = File_Load(path, 0, 0, -1, 0, 0);
    header = (int *)s->file;
    if (!header)
        return 0;
    s->owner = s;
    s->base = (char *)header;
    {
        int start = header[0];
        char *b0 = ((volatile Script *)s)->base;
        char *b1 = ((volatile Script *)s)->base;
        int exit;
        s->pc = (int *)(b0 + start);
        exit = header[1];
        s->frameCode = 0;
        s->exitCode = (int *)(b1 + exit);
    }
    s->f10 = 0;
    memset(s->regs, 0, 0x28);
    s->depth = 0;
    return 1;
}

void Script_PrepareSub(Script *s, int offset)
{
    s->pc = (int *)(s->base + offset);
    memset(s->regs, 0, 0x28);
    s->depth = 0;
}

void Script_PrepareSubAt(Script *script, int i, int d)
{
    Script *p = &script->subs[i];
    p->pc = (int *)(((int)script->subs[i].base) + d);
    memset(((char *)&script->subs[i].regs), 0, 0x28);
    script->subs[i].depth = 0;
}

void Script_Run(Script *s)
{
    s->pc = s->exitCode;
    while (s->pc) {
        if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
            return;
    }
}

void Script_Release(Script *o)
{
    if (o->owner == o) {
        Script_Run(o);
        if (((void *)o->vars)) {
            if (!(o->flags & 0x40))
                Mem_FreeHeap3(((void *)o->vars));
            o->varCount = 0;
            o->vars = 0;
            o->flags &= ~0x40;
        }
        if (((void *)o->tasks)) {
            if (!(o->flags & 0x20))
                __vec_delete(((void *)o->tasks), -1, 0x1E0, 0, 1, 0);
            o->taskCount = 0;
            o->tasks = 0;
            o->flags &= ~0x20;
        }
        if (((void *)o->subs)) {
            __vec_delete(((void *)o->subs), -1, 0xE0, Script_Dtor, 1, 0);
            o->subs = 0;
            o->subCount = 0;
        }
        if (o->file) {
            if (!(o->flags & 2))
                File_Free(o->file);
            o->file = 0;
            o->flags &= ~2;
        }
        o->owner = 0;
    }
}

typedef int (*OpFn)(Script *);

extern "C" {
extern OpFn g_ScriptOpGroups[256];
}

int Script_Update(Script *s, int flag)
{
    int i;
    if (s->frameCode)
        Script_RunAt(s, s->frameCode);
    while (s->pc) {
        if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
            break;
    }
    if (s->flags & 1)
        return 0;
    for (i = 0; i < s->subCount; i++) {
        if (s->subs[i].frameCode)
            Script_RunAt(&s->subs[i], s->subs[i].frameCode);
        while (s->subs[i].pc) {
            if (!g_ScriptOpGroups[*s->subs[i].pc & 0xFF](&s->subs[i]))
                break;
        }
    }
    if (flag)
        RenderTask_UpdateAll((MobLayout *)s);
    return 1;
}

int *Script_RunAt(Script *s, int *pc)
{
    int *saved = s->pc;
    s->pc = pc;
    if (s->pc) {
        do {
            if (!g_ScriptOpGroups[*s->pc & 0xFF](s))
                break;
        } while (s->pc);
    }
    int *end = s->pc;
    s->pc = saved;
    return end;
}

void Script_UpdateSub(Script *s, int index)
{
    Script *sub = &s->subs[index];
    if (sub->frameCode != 0)
        Script_RunAt(sub, sub->frameCode);
    sub = &s->subs[index];
    while (sub->pc != 0) {
        if (g_ScriptOpGroups[*sub->pc & 0xFF](sub) == 0)
            break;
        sub = &s->subs[index];
    }
}

void Script_StopSub(Script *s, int index)
{
    s->subs[index].pc = 0;
}

int Script_Arg(Script *s, int i)
{
    if (i >= 0x7FFFFF00)
        i = s->owner->vars[i - 0x7FFFFF00];
    return i;
}

int Script_VarIndex(Script *script, int i)
{
    if (i >= 0x7FFFFF00)
        i -= 0x7FFFFF00;
    return i;
}
