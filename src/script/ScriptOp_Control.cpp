#include "game/addr.h"
#include "game/dispatch.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/script_task_funcs.h"
#include "game/force_inline.h"

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern void __vec_delete(void *, int, int, void *, int, int);
}

struct ScriptView : Script {
    ORIGINAL_CTOR(ScriptView, (), (void *), (self), Script_Init);
};

struct ScriptTaskView : ScriptTask {
    ORIGINAL_CTOR(ScriptTaskView, (), (void *), (self), ScriptTask_Init);
};

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

FORCE_INLINE void SetResult(Script *script, Addr value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void FinishScript(Script *script)
{
    script->owner->flags |= SCRIPT_FINISHED;
    script->pc = 0;
}

FORCE_INLINE void ResetVars(Script *script, int count)
{
    script->owner->varCount = count;
    script->owner->vars = (int *)Mem_NewArray(script->owner->varCount << 2);
    // Original bug: clears the wrong block when a sub script does this.
    memset(script->vars, 0, script->owner->varCount << 2);
}

FORCE_INLINE void NewVars(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    ResetVars(script, *a);
}

FORCE_INLINE void FreeVars(Script *script)
{
    if (script->owner->vars) {
        if (!(script->flags & SCRIPT_KEEP_VARS))
            Mem_FreeHeap3(script->owner->vars);
        // Original bug: vars still points to the freed block, so Script_Release frees it again.
        script->owner->varCount = 0;
    }
    script->pc += 1;
}

FORCE_INLINE void StartScriptTask(Script *script, int *&a)
{
    ScriptTaskView *task = new ScriptTaskView;
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    SetResult(script, ScriptTask_LoadFile(task, (const char *)script->pc));
    if (script->flags & SCRIPT_HAS_MATRIX) {
        task->script.flags |= SCRIPT_HAS_MATRIX;
        memcpy(task->script.mtx, script->mtx, sizeof(script->mtx));
        task->script.layer = script->layer;
    }
    SkipString(script);
}

FORCE_INLINE void SetSpeed(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    script->owner->speed = *a;
}

FORCE_INLINE void GetSpeed(Script *script)
{
    int speed = script->owner->speed;
    script->pc += 1;
    SetResult(script, speed);
}

FORCE_INLINE void NewSubs(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    script->subCount = *a;
    script->subs = (ScriptView *)__vec_new(0, script->subCount, sizeof(ScriptView), (void *)Script_Init);
    for (int i = 0; i < script->subCount; i++) {
        script->subs[i].owner = script;
        script->subs[i].base = script->base;
    }
}

FORCE_INLINE void FreeSubs(Script *script)
{
    if (script->subs) {
        __vec_delete(script->subs, -1, sizeof(ScriptView), (void *)Script_Dtor, 1, 0);
        script->subs = 0;
        script->subCount = 0;
    }
    script->pc += 1;
}

FORCE_INLINE void StopSub(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    script->owner->subs[*a].pc = 0;
    script->owner->subs[*a].frameCode = 0;
    script->owner->subs[*a].drawCode = 0;
}

FORCE_INLINE int *CodeAddress(Script *script, int word)
{
    int offset = script->pc[word];
    return (int *)(script->base + offset);
}

FORCE_INLINE void SetDrawCode(Script *script)
{
    script->drawCode = CodeAddress(script, 1);
    script->pc += 2;
}

FORCE_INLINE void SetFrameCode(Script *script)
{
    script->frameCode = CodeAddress(script, 1);
    script->pc += 2;
}

FORCE_INLINE void SetExitCode(Script *script)
{
    script->exitCode = CodeAddress(script, 1);
    script->pc += 2;
}

FORCE_INLINE void SetOwnerFlags(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    script->owner->flags |= *a;
}

FORCE_INLINE void LoadScript(Script *script)
{
    script->pc += 1;
    ScriptView *newScript = new ScriptView;
    Script_LoadFile(newScript, script->str);
    SetResult(script, (Addr)newScript);
    SkipString(script);
}

FORCE_INLINE void DeleteScript(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Script_Dtor((Script *)AS_POINTER(*a), 3);
}

FORCE_INLINE void UpdateScript(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Script_Update((Script *)AS_POINTER(*a), 1);
}

FORCE_INLINE void ShareVars(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    if (*a) {
        script->owner->vars = (int *)AS_POINTER(*a);
        script->owner->varCount = *b;
        // Original bug: Script_Release looks for this flag in the owner.
        script->flags |= SCRIPT_KEEP_VARS;
        SetResult(script, 1);
    } else {
        ResetVars(script, *c);
        SetResult(script, 0);
    }
}

FORCE_INLINE void GetSubCode(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    SetResult(script, (Addr)script->owner->subs[*a].pc);
}

FORCE_INLINE void GetOwnerFlags(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    SetResult(script, script->owner->flags & *a);
}

FORCE_INLINE void ClearDrawCode(Script *script)
{
    script->drawCode = 0;
    script->pc += 1;
}

FORCE_INLINE void ClearFrameCode(Script *script)
{
    script->frameCode = 0;
    script->pc += 1;
}

FORCE_INLINE void ClearExitCode(Script *script)
{
    script->exitCode = 0;
    script->pc += 1;
}

FORCE_INLINE void TestEqual(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a == *b);
}

FORCE_INLINE void TestNotEqual(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a != *b);
}

FORCE_INLINE void TestLess(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a < *b);
}

FORCE_INLINE void TestLessOrEqual(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a <= *b);
}

FORCE_INLINE void TestGreater(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a > *b);
}

FORCE_INLINE void TestGreaterOrEqual(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetResult(script, *a >= *b);
}

FORCE_INLINE int *AfterStringAt(Script *script, int *text)
{
    script->pc = text;
    int size = strlen(script->str) + 1;
    return text + STRING_WORDS(size);
}

int *ScriptOp_Control(ScriptView *script)
{
    int *a;
    int *b;
    int *c;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        script->pc = 0;
        break;
    case 1:
        FinishScript(script);
        break;
    case 2:
        if (script->wait == 0) {
            Script_ReadOpOperand(script, script->pc, &a);
            script->timer = 0;
            script->wait = *a << 8;
            return 0;
        }
        script->timer += script->owner->speed;
        if (script->timer < script->wait)
            return 0;
        script->timer = 0;
        script->wait = 0;
        script->pc += 3;
        break;
    case 3:
        NewVars(script, a);
        break;
    case 4:
        FreeVars(script);
        break;
    case 5:
        StartScriptTask(script, a);
        break;
    case 6:
        if (script->timer == 0) {
            Script_ReadOpOperand(script, script->pc, &a);
            script->timer = *a;
            return 0;
        }
        if (--script->timer != 0)
            return 0;
        script->pc += 3;
        break;
    case 7:
        SetSpeed(script, a);
        break;
    case 8:
        GetSpeed(script);
        break;
    case 9:
        Script_ReadOpOperand(script, script->pc, &a);
        if (ScriptTask_FindById(*a))
            return 0;
        script->pc += 3;
        break;
    case 10:
        NewSubs(script, a);
        break;
    case 11:
        FreeSubs(script);
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Script_PrepareSub(&script->owner->subs[*a], *script->pc);
        script->pc += 1;
        break;
    case 13:
        StopSub(script, a);
        break;
    case 14: {
        int *pc = Script_ReadOpOperand(script, script->pc, &a);
        if (script->owner->subs[*a].pc)
            return 0;
        script->pc = pc;
        break;
    }
    case 15:
        SetDrawCode(script);
        break;
    case 16:
        SetFrameCode(script);
        break;
    case 17:
        SetExitCode(script);
        break;
    case 18:
        SetOwnerFlags(script, a);
        break;
    case 19:
        SetOwnerFlags(script, a);
        break;
    case 20:
        LoadScript(script);
        break;
    case 21:
        DeleteScript(script, a);
        break;
    case 22:
        UpdateScript(script, a);
        break;
    case 23:
        ShareVars(script, a, b, c);
        break;
    case 24:
        GetSubCode(script, a);
        break;
    case 25:
        GetOwnerFlags(script, a);
        break;
    case 26:
        ClearDrawCode(script);
        break;
    case 27:
        ClearFrameCode(script);
        break;
    case 28:
        ClearExitCode(script);
        break;
    case 50:
        script->pc = AfterStringAt(script, script->pc + 1);
        break;
    case 51:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 52:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 53:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
    case 54:
        script->pc += 2;
        break;
    case 55:
        script->pc += 2;
        break;
    case 98:
        script->pc = AfterStringAt(script, AfterStringAt(script, script->pc + 1));
        break;
    case 99:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 100:
        TestEqual(script, a, b);
        break;
    case 101:
        TestNotEqual(script, a, b);
        break;
    case 102:
        TestLess(script, a, b);
        break;
    case 103:
        TestLessOrEqual(script, a, b);
        break;
    case 104:
        TestGreater(script, a, b);
        break;
    case 105:
        TestGreaterOrEqual(script, a, b);
        break;
    }
    return script->pc;
}
