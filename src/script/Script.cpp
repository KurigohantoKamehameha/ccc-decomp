#include "game/ref.h"
#include "game/addr.h"
#include "game/script.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/script_funcs.h"
#include "game/script_globals.h"
#include "game/script_state.h"
#include "game/vfpu_funcs.h"

extern "C" {
void __vec_delete(void *, int, int, void *, int, int);
}

// Values from here up are script variables, everything below is a plain number.
enum {
    FIRST_VARIABLE = 0x7FFFFF00
};

// The registers, both timers and both results are cleared together.
enum {
    STATE_SIZE = 10 * sizeof(int)
};

Addr Script_GetCodeAddr(Script *script, int offset)
{
    return (Addr)script->base + offset;
}

void Script_SetMemRefHandler(ScriptMemRefHandler handler)
{
    g_ScriptMemRefHandler = handler;
}

void *Script_MemRef(Script *script, int type, int offset)
{
    char *base = 0;
    switch (type) {
    case 0:
        base = (char *)script->regs;
        break;
    case 1:
        base = (char *)script->owner->regs;
        break;
    default:
        if (g_ScriptMemRefHandler)
            return g_ScriptMemRefHandler(script, type, offset);
        break;
    }
    return base + offset;
}

int *Script_ReadOpOperand(Script *script, int *pc, int **out)
{
    switch (pc[1]) {
    case SCRIPT_OPERAND_INT:
    case SCRIPT_OPERAND_FLOAT:
        *out = &pc[2];
        break;
    case SCRIPT_OPERAND_MEMORY:
        *out = (int *)Script_MemRef(script, pc[2] >> 24, pc[2] & 0xFFFFFF);
        break;
    case SCRIPT_OPERAND_VARIABLE:
        *out = &script->owner->vars[pc[2]];
        break;
    }
    return pc + 3;
}

int *Script_ReadOpOperands2(Script *script, int *pc, int **first, int **second)
{
    switch (pc[1]) {
    case SCRIPT_OPERAND_INT:
    case SCRIPT_OPERAND_FLOAT:
        *first = &pc[2];
        break;
    case SCRIPT_OPERAND_MEMORY:
        *first = (int *)Script_MemRef(script, pc[2] >> 24, pc[2] & 0xFFFFFF);
        break;
    case SCRIPT_OPERAND_VARIABLE:
        *first = &script->owner->vars[pc[2]];
        break;
    }
    switch (pc[3]) {
    case SCRIPT_OPERAND_INT:
    case SCRIPT_OPERAND_FLOAT:
        *second = &pc[4];
        break;
    case SCRIPT_OPERAND_MEMORY:
        *second = (int *)Script_MemRef(script, pc[4] >> 24, pc[4] & 0xFFFFFF);
        break;
    case SCRIPT_OPERAND_VARIABLE:
        *second = &script->owner->vars[pc[4]];
        break;
    }
    return pc + 5;
}

int *Script_ReadOperand(Script *script, int *pc, int **out)
{
    switch (pc[0]) {
    case SCRIPT_OPERAND_INT:
    case SCRIPT_OPERAND_FLOAT:
        *out = &pc[1];
        break;
    case SCRIPT_OPERAND_MEMORY:
        *out = (int *)Script_MemRef(script, pc[1] >> 24, pc[1] & 0xFFFFFF);
        break;
    case SCRIPT_OPERAND_VARIABLE:
        *out = &script->owner->vars[pc[1]];
        break;
    }
    return pc + 2;
}

Script *Script_Init(Script *script)
{
    float identity[16];
    float *mtx;
    script->flags = 0;
    script->speed = 0x100;
    script->pc = 0;
    script->depth = 0;
    script->subCount = 0;
    script->varCount = 0;
    script->base = 0;
    script->vars = 0;
    script->subs = 0;
    script->tasks = 0;
    mtx = script->mtx;
    script->taskCount = 0;
    script->exitCode = 0;
    script->drawCode = 0;
    script->frameCode = 0;
    script->owner = 0;
    script->file = 0;
    Vfpu_Mat4Identity(identity);
    memcpy(mtx, identity, sizeof(identity));
    script->layer = 0;
    memset(script->regs, 0, STATE_SIZE);
    return script;
}

void Script_Dtor(Script *script, int flags)
{
    if (script) {
        Script_Release(script);
        if (flags & 1)
            Mem_Free(script);
    }
}

int Script_AttachFile(Script *script, int *header)
{
    script->owner = script;
    script->base = (char *)header;
    {
        // The original reads the base again for each address.
        int start = header[0];
        char *base = ((volatile Script *)script)->base;
        char *endBase = ((volatile Script *)script)->base;
        script->pc = (int *)(base + start);
        int exit = header[1];
        script->frameCode = 0;
        script->exitCode = (int *)(endBase + exit);
    }
    script->drawCode = 0;
    return 1;
}

int Script_LoadFile(Script *script, const char *path)
{
    int *header;
    script->file = File_Load(path, 0, 0, -1, 0, 0);
    header = (int *)script->file;
    if (!header)
        return 0;
    script->owner = script;
    script->base = (char *)header;
    {
        // The original reads the base again for each address.
        int start = header[0];
        char *base = ((volatile Script *)script)->base;
        char *endBase = ((volatile Script *)script)->base;
        script->pc = (int *)(base + start);
        int exit = header[1];
        script->frameCode = 0;
        script->exitCode = (int *)(endBase + exit);
    }
    script->drawCode = 0;
    memset(script->regs, 0, STATE_SIZE);
    script->depth = 0;
    return 1;
}

void Script_PrepareSub(Script *script, Addr offset)
{
    script->pc = (int *)(script->base + offset);
    memset(script->regs, 0, STATE_SIZE);
    script->depth = 0;
}

void Script_PrepareSubAt(Script *script, int index, int offset)
{
    Script *sub = &script->subs[index];
    sub->pc = (int *)(script->subs[index].base + offset);
    memset(script->subs[index].regs, 0, STATE_SIZE);
    script->subs[index].depth = 0;
}

void Script_RunExit(Script *script)
{
    script->pc = script->exitCode;
    while (script->pc) {
        if (!g_ScriptOpGroups[*script->pc & 0xFF](script))
            return;
    }
}

void Script_Release(Script *script)
{
    if (script->owner == script) {
        Script_RunExit(script);
        if (script->vars) {
            if (!(script->flags & SCRIPT_KEEP_VARS))
                Mem_FreeHeap3(script->vars);
            script->varCount = 0;
            script->vars = 0;
            script->flags &= ~SCRIPT_KEEP_VARS;
        }
        if (script->tasks) {
            if (!(script->flags & SCRIPT_KEEP_TASKS))
                __vec_delete(script->tasks, -1, sizeof(RenderTask), 0, 1, 0);
            script->taskCount = 0;
            script->tasks = 0;
            script->flags &= ~SCRIPT_KEEP_TASKS;
        }
        if (script->subs) {
            __vec_delete(script->subs, -1, sizeof(Script), (void *)Script_Dtor, 1, 0);
            script->subs = 0;
            script->subCount = 0;
        }
        if (script->file) {
            if (!(script->flags & SCRIPT_KEEP_FILE))
                File_Free(script->file);
            script->file = 0;
            script->flags &= ~SCRIPT_KEEP_FILE;
        }
        script->owner = 0;
    }
}

int Script_Update(Script *script, int updateTasks)
{
    int i;
    if (script->frameCode)
        Script_RunAt(script, script->frameCode);
    while (script->pc) {
        if (!g_ScriptOpGroups[*script->pc & 0xFF](script))
            break;
    }
    if (script->flags & SCRIPT_FINISHED)
        return 0;
    for (i = 0; i < script->subCount; i++) {
        if (script->subs[i].frameCode)
            Script_RunAt(&script->subs[i], script->subs[i].frameCode);
        while (script->subs[i].pc) {
            if (!g_ScriptOpGroups[*script->subs[i].pc & 0xFF](&script->subs[i]))
                break;
        }
    }
    if (updateTasks)
        RenderTask_UpdateAll((MobLayout *)script);
    return 1;
}

int *Script_RunAt(Script *script, int *pc)
{
    int *saved = script->pc;
    script->pc = pc;
    while (script->pc) {
        if (!g_ScriptOpGroups[*script->pc & 0xFF](script))
            break;
    }
    int *end = script->pc;
    script->pc = saved;
    return end;
}

void Script_UpdateSub(Script *script, int index)
{
    Script *sub = &script->subs[index];
    if (sub->frameCode)
        Script_RunAt(sub, sub->frameCode);
    sub = &script->subs[index];
    while (sub->pc) {
        if (!g_ScriptOpGroups[*sub->pc & 0xFF](sub))
            break;
        sub = &script->subs[index];
    }
}

void Script_StopSub(Script *script, int index)
{
    script->subs[index].pc = 0;
}

int Script_Arg(Script *script, int value)
{
    if (value >= FIRST_VARIABLE)
        value = script->owner->vars[value - FIRST_VARIABLE];
    return value;
}

int Script_VarIndex(Script *script, int value)
{
    if (value >= FIRST_VARIABLE)
        value -= FIRST_VARIABLE;
    return value;
}
