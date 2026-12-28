#include "game/script.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

extern "C" {
int *ScriptOp_RenderWave(Script *script)
{
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        int e = Script_Arg(script, script->pc[5]);
        int f = Script_Arg(script, script->pc[6]);
        RenderTask_StartWave(script, a, b, c, d, e, f, TASK_WAVE_POSITION);
        pc = script->pc + 7;
        script->pc = pc;
        break;
    }
    case 1: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        int e = Script_Arg(script, script->pc[5]);
        int f = Script_Arg(script, script->pc[6]);
        RenderTask_StartWave(script, a, b, c, d, e, f, TASK_WAVE_SCALE);
        pc = script->pc + 7;
        script->pc = pc;
        break;
    }
    case 2: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        int e = Script_Arg(script, script->pc[5]);
        int f = Script_Arg(script, script->pc[6]);
        RenderTask_StartWave(script, a, b, c, d, e, f, TASK_WAVE_ROTATION);
        pc = script->pc + 7;
        script->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        script->owner->tasks[i].wave[j].flags = 0;
        pc = script->pc + 3;
        script->pc = pc;
        break;
    }
    }
    return pc;
}
}
