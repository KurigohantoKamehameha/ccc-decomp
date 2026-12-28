#include "game/layout_funcs.h"
#include "game/render_task.h"
#include "game/res_table_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/force_inline.h"

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void SkipStringAt(Script *script, int words)
{
    int *pc = script->pc;
    int size = strlen((const char *)(pc + words)) + 1;
    pc += STRING_WORDS(size) + words;
    script->pc = pc;
}

FORCE_INLINE Mob *TaskMob(Script *script, int i)
{
    return (Mob *)script->owner->tasks[i].param;
}

FORCE_INLINE void PlayAnim(Mob *mob, int animation, int loop)
{
    Mob_Play(mob, -1, animation, 0);
    if (loop)
        mob->flags |= MOB_LOOPS;
    else
        mob->flags &= ~MOB_LOOPS;
}

FORCE_INLINE void AddResource(Script *script)
{
    int id = Script_Arg(script, script->pc[1]);
    ResTable_Add((const char *)(script->pc + 2), id);
    SkipStringAt(script, 2);
}

FORCE_INLINE void RemoveResource(Script *script)
{
    ResTable_Remove(Script_Arg(script, script->pc[1]));
    script->pc += 2;
}

FORCE_INLINE void CreateTaskMob(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int slots = Script_Arg(script, script->pc[2]);
    Script *layout = (Script *)script->owner->tasks[i].data;
    script->owner->tasks[i].param = Mob_CreateOrFail(slots, layout, layout->taskCount, 0, 0);
    script->pc += 3;
}

FORCE_INLINE void DeleteTaskMob(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    Mob *mob = TaskMob(script, i);
    if (mob) {
        Mob_Delete(mob);
        script->owner->tasks[i].param = 0;
    }
    script->pc += 2;
}

FORCE_INLINE void SetMobPack(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int slot = Script_Arg(script, script->pc[2]);
    int pack = Script_Arg(script, script->pc[3]);
    TaskMob(script, i)->packs[slot] = pack;
    script->pc += 4;
}

FORCE_INLINE void PlayMob(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int animation = Script_Arg(script, script->pc[2]);
    int loop = Script_Arg(script, script->pc[3]);
    Mob *mob = TaskMob(script, i);
    PlayAnim(mob, animation, loop);
    script->pc += 4;
}

FORCE_INLINE void SetMobFlags(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    unsigned int flags = Script_Arg(script, script->pc[2]);
    TaskMob(script, i)->flags |= flags;
    script->pc += 3;
}

FORCE_INLINE void ClearMobFlags(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    unsigned int flags = Script_Arg(script, script->pc[2]);
    TaskMob(script, i)->flags &= ~flags;
    script->pc += 3;
}

FORCE_INLINE void SetMobTime(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int time = Script_Arg(script, script->pc[2]);
    Mob_SetTime(TaskMob(script, i), time);
    script->pc += 3;
}

FORCE_INLINE void SetMobStep(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int step = Script_Arg(script, script->pc[2]);
    TaskMob(script, i)->step = step;
    script->pc += 3;
}

FORCE_INLINE void IsMobDone(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    Mob *mob = TaskMob(script, i);
    SetResult(script, 1);
    if (!(mob->flags & MOB_LOOPS) && !(mob->flags & MOB_ENDED)) {
        SetResult(script, 0);
    }
    script->pc += 2;
}

FORCE_INLINE void ChangeMobAnim(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    int animation = Script_Arg(script, script->pc[2]);
    int loop = Script_Arg(script, script->pc[3]);
    Mob *mob = TaskMob(script, i);
    if (mob->animIndex != animation) {
        PlayAnim(mob, animation, loop);
    }
    script->pc += 4;
}

int *ScriptOp_MobCtrl(Script *script)
{
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        AddResource(script);
        break;
    case 1:
        RemoveResource(script);
        break;
    case 2:
        CreateTaskMob(script);
        break;
    case 3:
        DeleteTaskMob(script);
        break;
    case 4:
        SetMobPack(script);
        break;
    case 5:
        PlayMob(script);
        break;
    case 6: {
        int i = Script_Arg(script, script->pc[1]);
        RenderTask *task = &script->owner->tasks[i];
        Mob *mob = (Mob *)task->param;
        if (task->frame == -1) {
            script->pc += 2;
            return 0;
        }
        if (!(mob->flags & MOB_LOOPS) && !(mob->flags & MOB_ENDED))
            return 0;
        script->pc += 2;
        break;
    }
    case 7:
        SetMobFlags(script);
        break;
    case 8:
        ClearMobFlags(script);
        break;
    case 9:
        SetMobTime(script);
        break;
    case 10:
        SetMobStep(script);
        break;
    case 11:
        IsMobDone(script);
        break;
    case 12:
        ChangeMobAnim(script);
        break;
    }
    return script->pc;
}
