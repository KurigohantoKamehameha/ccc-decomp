#include "game/layout_res.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/render_task.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/force_inline.h"

FORCE_INLINE Script *TaskLayout(Script *script, int i)
{
    return (Script *)script->owner->tasks[i].data;
}

FORCE_INLINE void SkipStringAt(Script *script, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + words)) + 1;
    pc += STRING_WORDS(size) + words;
    script->pc = pc;
}

FORCE_INLINE void LoadLayout(Script *script)
{
    int id = Script_Arg(script, script->pc[1]);
    int count = Script_Arg(script, script->pc[2]);
    LayoutRes_Load((const char *)(script->pc + 3), id, (void *)count);
    SkipStringAt(script, 3);
}

FORCE_INLINE void UnloadLayout(Script *script)
{
    LayoutRes_Unload(Script_Arg(script, script->pc[1]));
    script->pc += 2;
}

FORCE_INLINE void SetTaskLayout(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int id = Script_Arg(script, script->pc[2]);
    int shared = Script_Arg(script, script->pc[3]);
    script->owner->tasks[i].type = RENDER_TASK_MOB;
    script->owner->tasks[i].data = LayoutRes_Get(id, shared);
    script->owner->tasks[i].param = 0;
    if (id == 0x34 || id == 0x35)
        script->owner->tasks[i].type = RENDER_TASK_DIALOG_MOB;
    script->pc += 4;
}

FORCE_INLINE void ReturnTaskLayout(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int id = Script_Arg(script, script->pc[2]);
    Script *layout = TaskLayout(script, i);
    if (layout)
        LayoutRes_ReturnCopy(id, layout);
    script->pc += 3;
}

FORCE_INLINE void SetTaskFrame(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int frame = Script_Arg(script, script->pc[2]);
    Mob_SetFrame(TaskLayout(script, i), frame);
    script->pc += 3;
}

FORCE_INLINE void SetTaskPriority(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int priority = Script_Arg(script, script->pc[2]);
    Mob_SetPriority(TaskLayout(script, i), priority);
    script->pc += 3;
}

FORCE_INLINE void SetTaskPartLink(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int part = Script_Arg(script, script->pc[2]);
    int link = Script_Arg(script, script->pc[3]);
    TaskLayout(script, i)->tasks[part].link = link;
    script->pc += 4;
}

FORCE_INLINE void MoveTaskRootParts(Script *script, Vec3A &offset)
{
    int i = Script_Arg(script, script->pc[1]);
    int x = Script_Arg(script, script->pc[2]);
    int y = Script_Arg(script, script->pc[3]);
    int z = Script_Arg(script, script->pc[4]);
    Script *layout = TaskLayout(script, i);
    offset.x = (float)x;
    offset.y = (float)y;
    offset.z = (float)z;
    Mob_MoveRootParts(layout, &offset);
    script->pc += 5;
}

FORCE_INLINE void UseLinkedFrame(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int part = Script_Arg(script, script->pc[2]);
    Script_Arg(script, script->pc[3]);
    TaskLayout(script, i)->tasks[part].flags |= RENDER_TASK_LINKED_FRAME;
    script->pc += 4;
}

FORCE_INLINE void UseOwnFrame(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int part = Script_Arg(script, script->pc[2]);
    Script_Arg(script, script->pc[3]);
    TaskLayout(script, i)->tasks[part].flags &= ~RENDER_TASK_LINKED_FRAME;
    script->pc += 4;
}

FORCE_INLINE void SetTaskPartImage(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int part = Script_Arg(script, script->pc[2]);
    int index = Script_Arg(script, script->pc[3]);
    int image = Script_Arg(script, script->pc[4]);
    Mob_SetPartImage(TaskLayout(script, i), part, index, image);
    script->pc += 5;
}

FORCE_INLINE void SetTaskPartFrame(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int part = Script_Arg(script, script->pc[2]);
    int frame = Script_Arg(script, script->pc[3]);
    Mob_SetPartFrame(TaskLayout(script, i), part, frame);
    script->pc += 4;
}

FORCE_INLINE void SetTaskPartFlags(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int flags = Script_Arg(script, script->pc[2]);
    Mob_SetPartFlags(TaskLayout(script, i), flags);
    script->pc += 3;
}

FORCE_INLINE void ClearTaskPartFlags(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int flags = Script_Arg(script, script->pc[2]);
    Mob_ClearPartFlags(TaskLayout(script, i), flags);
    script->pc += 3;
}

FORCE_INLINE void NewPartNames(Script *script)
{
    int count = Script_Arg(script, script->pc[1]);
    if (g_ScriptContext.extData->partNames == 0) {
        g_ScriptContext.extData->partNames = (char *)Mem_NewArray(count * 32);
        memset(g_ScriptContext.extData->partNames, 0, count * 32);
    }
    script->pc += 2;
}

FORCE_INLINE void SetPartName(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    strcpy(g_ScriptContext.extData->partNames + i * 32, (const char *)(script->pc + 2));
    SkipStringAt(script, 2);
}

int *ScriptOp_ExtData(Script *script)
{
    Vec3A offset;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        LoadLayout(script);
        break;
    case 1:
        UnloadLayout(script);
        break;
    case 2:
        SetTaskLayout(script);
        break;
    case 3:
        ReturnTaskLayout(script);
        break;
    case 4:
        SetTaskFrame(script);
        break;
    case 5:
        SetTaskPriority(script);
        break;
    case 6:
        SetTaskPartLink(script);
        break;
    case 7:
        MoveTaskRootParts(script, offset);
        break;
    case 8:
        UseLinkedFrame(script);
        break;
    case 9:
        UseOwnFrame(script);
        break;
    case 10:
        SetTaskPartImage(script);
        break;
    case 11:
        SetTaskPartFrame(script);
        break;
    case 12:
        SetTaskPartFlags(script);
        break;
    case 13:
        ClearTaskPartFlags(script);
        break;
    case 14:
        NewPartNames(script);
        break;
    case 15:
        SetPartName(script);
        break;
    }
    return script->pc;
}
