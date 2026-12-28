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
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int amplitude = Script_Arg(script, script->pc[3]);
        int damping = Script_Arg(script, script->pc[4]);
        int speed = Script_Arg(script, script->pc[5]);
        int angle = Script_Arg(script, script->pc[6]);
        RenderTask_StartWave(script, index, axis, amplitude, damping, speed, angle, TASK_WAVE_POSITION);
        pc = script->pc + 7;
        script->pc = pc;
        break;
    }
    case 1: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int amplitude = Script_Arg(script, script->pc[3]);
        int damping = Script_Arg(script, script->pc[4]);
        int speed = Script_Arg(script, script->pc[5]);
        int angle = Script_Arg(script, script->pc[6]);
        RenderTask_StartWave(script, index, axis, amplitude, damping, speed, angle, TASK_WAVE_SCALE);
        pc = script->pc + 7;
        script->pc = pc;
        break;
    }
    case 2: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int amplitude = Script_Arg(script, script->pc[3]);
        int damping = Script_Arg(script, script->pc[4]);
        int speed = Script_Arg(script, script->pc[5]);
        int angle = Script_Arg(script, script->pc[6]);
        RenderTask_StartWave(script, index, axis, amplitude, damping, speed, angle, TASK_WAVE_ROTATION);
        pc = script->pc + 7;
        script->pc = pc;
        break;
    }
    case 3: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        script->owner->tasks[index].wave[axis].flags = 0;
        pc = script->pc + 3;
        script->pc = pc;
        break;
    }
    }
    return pc;
}
}
