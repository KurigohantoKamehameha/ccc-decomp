#include "game/addr.h"
#include "game/actor_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/collision_funcs.h"
#include "game/day_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_globals.h"
#include "game/field_status_funcs.h"
#include "game/file_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/layout_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pad_funcs.h"
#include "game/pak_funcs.h"
#include "game/pad.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/vec_ops.h"
#include "game/save_dialog.h"
#include "game/actor_flags.h"
#include "game/motion_set.h"
#ifdef CCC_PORT
#include "reading.h"
#endif

using namespace vec_ops;

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern void __vec_delete(void *, int, int, void *, int, int);
extern int func_08806D18(void);
}

void ScriptOp_FieldObjStub(void *arg0)
{
}

int ScriptOp_RenderTaskStub2(int *pc, int arg)
{
    return 1;
}

int ScriptOp_RenderTaskStub5(int arg, int *pc, int arg2)
{
    return 1;
}

int *ScriptOp_Vars(Script *script)
{
    int value = Script_Arg(script, script->pc[1]);
    int index = Script_VarIndex(script, script->pc[2]);
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        script->owner->vars[index] = value;
        break;
    case 1:
        script->owner->vars[index] += value;
        break;
    case 2:
        script->owner->vars[index] -= value;
        break;
    case 3:
        script->owner->vars[index] *= value;
        break;
    case 4:
        script->owner->vars[index] /= value;
        break;
    case 5:
        script->owner->vars[index] %= value;
        break;
    }
    script->pc += 3;
    return script->pc;
}

int *ScriptOp_VarMath(Script *script)
{
    int op = (script->pc[0] >> 8) & 0xFF;
    int *val = 0;
    int value;
    int index;
    script->pc = Script_ReadOpOperand(script, script->pc, &val);
    value = *val;
    index = script->pc[0];
    switch (op) {
    case 0:
        script->owner->vars[index] = value;
        break;
    case 1:
        script->owner->vars[index] += value;
        break;
    case 2:
        script->owner->vars[index] -= value;
        break;
    case 3:
        script->owner->vars[index] *= value;
        break;
    case 4:
        script->owner->vars[index] /= value;
        break;
    case 5:
        script->owner->vars[index] %= value;
        break;
    }
    script->pc += 2;
    return script->pc;
}

int *ScriptOp_Compare(Script *script)
{
    int x = Script_Arg(script, script->pc[1]);
    int y = Script_Arg(script, script->pc[2]);
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0:
        if (x != y) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 1:
        if (x == y) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 2:
        if (x >= y) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 3:
        if (x > y) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 4:
        if (x <= y) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 5:
        if (x < y) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 6:
        if ((x & y) == 0) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 7:
        if ((x & y) != 0) {
            script->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 8:
        if (y >= x || y < 0) {
            int k = (x + 3) * 4;
            script->pc = (int *)((char *)pc + k);
        } else {
            int off = (pc + 3)[y];
            script->pc = (int *)(script->base + off);
        }
        return script->pc;
    }
    {
        int off = pc[3];
        pc = (int *)(script->base + off);
    }
    script->pc = pc;
    return pc;
}

int *ScriptOp_RenderPos(Script *script)
{
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int value = Script_Arg(script, script->pc[3]);
        script->owner->tasks[index].position[axis].base = script->owner->tasks[index].position[axis].current =
            (float)value;
        script->owner->tasks[index].position[axis].flags |= TASK_TRACK_USED;
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN | RENDER_TASK_MOVED;
        script->pc += 4;
        break;
    }
    case 1: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int to = Script_Arg(script, script->pc[3]);
        int duration = Script_Arg(script, script->pc[4]);
        RenderTask_AnimatePos(script, index, axis, to, duration, TASK_MOVE_LINEAR);
        script->pc += 5;
        break;
    }
    case 2: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int to = Script_Arg(script, script->pc[3]);
        int duration = Script_Arg(script, script->pc[4]);
        RenderTask_AnimatePos(script, index, axis, to, duration, TASK_MOVE_EASE_IN);
        script->pc += 5;
        break;
    }
    case 3: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int to = Script_Arg(script, script->pc[3]);
        int duration = Script_Arg(script, script->pc[4]);
        RenderTask_AnimatePos(script, index, axis, to, duration, TASK_MOVE_EASE_OUT);
        script->pc += 5;
        break;
    }
    case 4: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int x = Script_Arg(script, script->pc[3]);
        int y = Script_Arg(script, script->pc[4]);
        int z = Script_Arg(script, script->pc[5]);
        script->owner->tasks[index].position[axis].from = (float)x;
        script->owner->tasks[index].position[axis].to = (float)y;
        script->owner->tasks[index].position[axis].offset = (float)z;
        script->owner->tasks[index].position[axis].flags &= ~TASK_MOVE_ALL;
        script->owner->tasks[index].position[axis].flags |= TASK_TRACK_USED | (1 << TASK_MOVE_LOOP);
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN;
        script->pc += 6;
        break;
    }
    case 5: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int z = Script_Arg(script, script->pc[3]);
        script->owner->tasks[index].position[axis].offset = (float)z;
        script->owner->tasks[index].position[axis].flags &= ~TASK_MOVE_ALL;
        script->owner->tasks[index].position[axis].flags |= TASK_TRACK_USED | (1 << TASK_MOVE_SLIDE);
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN;
        script->pc += 4;
        break;
    }
    case 6: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int x = Script_Arg(script, script->pc[3]);
        int y = Script_Arg(script, script->pc[4]);
        int z = Script_Arg(script, script->pc[5]);
        script->owner->tasks[index].position[axis].from = (float)x;
        script->owner->tasks[index].position[axis].to = (float)y;
        script->owner->tasks[index].position[axis].offset = (float)z / 100.0f;
        script->owner->tasks[index].position[axis].flags &= ~TASK_MOVE_ALL;
        script->owner->tasks[index].position[axis].flags |= TASK_TRACK_USED | (1 << TASK_MOVE_LOOP);
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN;
        script->pc += 6;
        break;
    }
    case 50: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int k = Script_VarIndex(script, script->pc[3]);
        script->owner->vars[k] = (int)script->owner->tasks[i].position[j].base;
        script->pc += 4;
        break;
    }
    }
    return script->pc;
}

int *ScriptOp_RenderScale(Script *script)
{
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int value = Script_Arg(script, script->pc[3]);
        script->owner->tasks[index].scale[axis].current = (float)value;
        script->owner->tasks[index].scale[axis].flags &= ~TASK_SCALE_ALL;
        script->owner->tasks[index].scale[axis].flags |= TASK_TRACK_USED;
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN | RENDER_TASK_MOVED;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 1: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int from = Script_Arg(script, script->pc[3]);
        int to = Script_Arg(script, script->pc[4]);
        int duration = Script_Arg(script, script->pc[5]);
        RenderTask_AnimateScale(script, index, axis, from, to, duration, TASK_SCALE_LINEAR);
        pc = script->pc + 6;
        script->pc = pc;
        break;
    }
    case 2: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int from = Script_Arg(script, script->pc[3]);
        int to = Script_Arg(script, script->pc[4]);
        int duration = Script_Arg(script, script->pc[5]);
        RenderTask_AnimateScale(script, index, axis, from, to, duration, TASK_SCALE_EASE_IN);
        pc = script->pc + 6;
        script->pc = pc;
        break;
    }
    case 3: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int from = Script_Arg(script, script->pc[3]);
        int to = Script_Arg(script, script->pc[4]);
        int duration = Script_Arg(script, script->pc[5]);
        RenderTask_AnimateScale(script, index, axis, from, to, duration, TASK_SCALE_EASE_OUT);
        pc = script->pc + 6;
        script->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_RenderRot(Script *script)
{
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int value = Script_Arg(script, script->pc[3]);
        script->owner->tasks[index].rotation[axis].current = (float)value;
        script->owner->tasks[index].rotation[axis].flags &= ~TASK_ROTATE_ALL;
        script->owner->tasks[index].rotation[axis].flags |= TASK_TRACK_USED;
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN | RENDER_TASK_MOVED;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 1: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int value = Script_Arg(script, script->pc[3]);
        script->owner->tasks[index].rotation[axis].from = (float)value;
        script->owner->tasks[index].rotation[axis].flags &= ~TASK_ROTATE_ALL;
        script->owner->tasks[index].rotation[axis].flags |= TASK_TRACK_USED | (1 << TASK_ROTATE_SPIN);
        script->owner->tasks[index].flags |= RENDER_TASK_SHOWN;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 2: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int to = Script_Arg(script, script->pc[3]);
        int duration = Script_Arg(script, script->pc[4]);
        RenderTask_AnimateRot(script, index, axis, to, duration, TASK_ROTATE_LINEAR);
        pc = script->pc + 5;
        script->pc = pc;
        break;
    }
    case 3: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int to = Script_Arg(script, script->pc[3]);
        int duration = Script_Arg(script, script->pc[4]);
        RenderTask_AnimateRot(script, index, axis, to, duration, TASK_ROTATE_EASE_IN);
        pc = script->pc + 5;
        script->pc = pc;
        break;
    }
    case 4: {
        int index = Script_Arg(script, script->pc[1]);
        int axis = Script_Arg(script, script->pc[2]);
        int to = Script_Arg(script, script->pc[3]);
        int duration = Script_Arg(script, script->pc[4]);
        RenderTask_AnimateRot(script, index, axis, to, duration, TASK_ROTATE_EASE_OUT);
        pc = script->pc + 5;
        script->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_RenderAnim(Script *script)
{
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(script, script->pc[1]);
        int v = Script_Arg(script, script->pc[2]);
        ((MobPart *)script->owner->tasks)[i].color.word = v;
        ((MobPart *)script->owner->tasks)[i].flags |= RENDER_TASK_SHOWN;
        pc = script->pc + 3;
        script->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(script, script->pc[1]);
        int colorTo = Script_Arg(script, script->pc[2]);
        int duration = Script_Arg(script, script->pc[3]);
        ((MobPart *)script->owner->tasks)[i].colorFrom.word = ((MobPart *)script->owner->tasks)[i].color.word;
        ((MobPart *)script->owner->tasks)[i].colorTo.word = colorTo;
        ((MobPart *)script->owner->tasks)[i].colorDuration = duration;
        ((MobPart *)script->owner->tasks)[i].colorTime = 0;
        ((MobPart *)script->owner->tasks)[i].colorFlags &= ~TASK_COLOR_ALL;
        ((MobPart *)script->owner->tasks)[i].colorFlags |= 1 << TASK_COLOR_FADE;
        ((MobPart *)script->owner->tasks)[i].flags |= RENDER_TASK_SHOWN;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 2: {
        int i = Script_Arg(script, script->pc[1]);
        int colorTo = Script_Arg(script, script->pc[2]);
        int duration = Script_Arg(script, script->pc[3]);
        ((MobPart *)script->owner->tasks)[i].colorFrom.word = ((MobPart *)script->owner->tasks)[i].color.word;
        ((MobPart *)script->owner->tasks)[i].colorTo.word = colorTo;
        ((MobPart *)script->owner->tasks)[i].colorDuration = duration;
        ((MobPart *)script->owner->tasks)[i].colorTime = 0;
        ((MobPart *)script->owner->tasks)[i].colorFlags &= ~TASK_COLOR_ALL;
        ((MobPart *)script->owner->tasks)[i].colorFlags |= 1 << TASK_COLOR_BLINK_TO_END;
        ((MobPart *)script->owner->tasks)[i].flags |= RENDER_TASK_SHOWN;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(script, script->pc[1]);
        int colorTo = Script_Arg(script, script->pc[2]);
        int duration = Script_Arg(script, script->pc[3]);
        ((MobPart *)script->owner->tasks)[i].colorFrom.word = ((MobPart *)script->owner->tasks)[i].color.word;
        ((MobPart *)script->owner->tasks)[i].colorTo.word = colorTo;
        ((MobPart *)script->owner->tasks)[i].colorDuration = duration;
        ((MobPart *)script->owner->tasks)[i].colorTime = 0;
        ((MobPart *)script->owner->tasks)[i].colorFlags &= ~TASK_COLOR_ALL;
        ((MobPart *)script->owner->tasks)[i].colorFlags |= 1 << TASK_COLOR_FADE_THEN_CLEAR;
        ((MobPart *)script->owner->tasks)[i].flags |= RENDER_TASK_SHOWN;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_Pad(Script *script)
{
    int *a;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int state, result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        state = g_Pad.btn[*a].pressed;
        result = 0;
        if (state == PAD_PRESSED || state == PAD_HELD)
            result = 1;
        result = (unsigned char)result;
        script->res = result;
        script->res2 = result;
        break;
    }
    case 1: {
        int result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = (unsigned char)(g_Pad.btn[*a].pressed == PAD_PRESSED);
#ifdef CCC_PORT
        result |= Reading_IsPressed(*a);
#endif
        script->res = result;
        script->res2 = result;
        break;
    }
    case 2: {
        int state, result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        state = g_Pad.btn[*a].pressed;
        result = 0;
        if (state == PAD_RELEASED || state == PAD_IDLE)
            result = 1;
        result = (unsigned char)result;
        script->res = result;
        script->res2 = result;
        break;
    }
    case 3: {
        int result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = (unsigned char)(g_Pad.btn[*a].pressed == PAD_RELEASED);
        script->res = result;
        script->res2 = result;
        break;
    }
    case 4: {
        int result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Pad_IsFastRepeat((PadRepeat *)&g_Pad, *a);
        script->res = result;
        script->res2 = result;
        break;
    }
    }
    return script->pc;
}

int *ScriptOp_NoOp(Script *script)
{
    return script->pc;
}

int *ScriptOp_Collision(Script *script)
{
    int *pc = script->pc;
    int *a;
    int *b;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n = strlen(script->str + 4) + 1;
        pc += STRING_WORDS(n) + 1;
        script->pc = pc;
        break;
    }
    case 1:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        File_Free((void *)AS_POINTER(g_FieldObjScripts[g_ScriptContext.object->scriptId].vars[*a]));
        pc = script->pc;
        break;
    case 0x14:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Collision_Delete((Collision *)AS_POINTER(*a));
        pc = script->pc;
        break;
    case 0x15:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Collision_SetEnabled((Collision *)AS_POINTER(*a), *b != 0);
        pc = script->pc;
        break;
    }
    return pc;
}

int *ScriptOp_Pak(Script *script)
{
    int *a;
    int *b;
    char buf[32];
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Pak_Request((char *)script->pc, *a, -1, 0, 0);
        pc = script->pc;
        n = strlen((const char *)pc) + 1;
        pc += STRING_WORDS(n);
        script->pc = pc;
        break;
    }
    case 1: {
        int result = Pak_PendingCount();
        script->res = result;
        script->res2 = result;
        pc = script->pc + 1;
        script->pc = pc;
        break;
    }
    case 2:
        pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = pc;
        ObjFile_ReleaseByFlags(*a, *b);
        pc = script->pc;
        break;
    case 3:
        if (Pak_PendingCount())
            return 0;
        pc = script->pc + 1;
        script->pc = pc;
        break;
    case 10: {
        int n = Day_GetRound();
        if (n == -1)
            sprintf(buf, "DATA/DAY%d", g_Save.chapter);
        else
            sprintf(buf, "DATA/ROUND%d", n);
        criFs_BeginGroup(buf, 0);
        pc = script->pc + 1;
        script->pc = pc;
        break;
    }
    case 11:
        criFs_EndGroup();
        pc = script->pc + 1;
        script->pc = pc;
        break;
    case 12: {
        int n;
        Pak_Release((Addr)(pc + 1));
        pc = script->pc;
        n = strlen((const char *)(pc + 1)) + 1;
        pc += STRING_WORDS(n) + 1;
        script->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_SaveDialog(Script *script)
{
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), SAVE_DIALOG_LOAD);
        script->pc++;
        break;
    case 1:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), SAVE_DIALOG_SAVE);
        script->pc++;
        break;
    case 2: {
        int v = SystemDialog_IsBusy(g_SystemDialog);
        script->res = v;
        script->res2 = v;
        script->pc++;
        break;
    }
    case 3:
        script->res = 0;
        script->res2 = 0;
        if (SaveDialog_GetResult(&((SaveDialogTask *)g_SystemDialog->saveDialog)->dialog, 0) == 0) {
            script->res = 1;
            script->res2 = 1;
        }
        script->pc++;
        break;
    }
    return script->pc;
}

int *ScriptOp_GameFlow(Script *script)
{
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int demoId = pc[1];
        int nextArea = pc[2];
        int entryPoint = pc[3];
        g_GameState.nextState = 2;
        g_GameState.demoId = demoId;
        g_GameState.nextArea = nextArea;
        g_GameState.entryPoint = entryPoint;
    }
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        script->pc += 4;
        break;
    case 1:
        script->pc = pc + 1;
        break;
    }
    return script->pc;
}

void ScriptOp_PlayMotionOf(Script *script, int loop, int keepFade, int hasTarget)
{
    int *a;
    int *b;
    Actor *act;
    Actor *tgt;
    char *p;
    int n;
    script->str = (char *)Script_ReadOpOperands2(script, script->pc, &a, &b);
    act = Actor_FindByName(script->str);
    tgt = act;
    p = script->str;
    n = strlen(p) + 1;
    script->pc = (int *)p + STRING_WORDS(n);
    if (hasTarget) {
        tgt = Actor_FindByName(script->str);
        if (!tgt)
            tgt = act;
        p = script->str;
        n = strlen(p) + 1;
        script->pc = (int *)p + STRING_WORDS(n);
    }
    if (act) {
        act->flags |= ACTOR_PLAYING_FIXED_MOTION;
        if (loop)
            *((unsigned int *)act->motionSet) |= MOTION_SET_LOOP;
        else
            *((unsigned int *)act->motionSet) &= ~MOTION_SET_LOOP;
        if (!keepFade)
            *((unsigned int *)act->motionSet) &= ~MOTION_SET_FADE;
        Actor_PlayMotionOf(act, tgt, *a, *b, 0.0f);
        *((unsigned int *)act->motionSet) |= MOTION_SET_FADE;
        act->scriptMotion = *b;
        act->footprintDelay = 4;
    }
}

int *ScriptOp_FieldStatus(Script *script)
{
    if (((*script->pc >> 8) & 0xFF) == 0) {
        int v = FieldStatus_GetFlags();
        script->res = v;
        script->res2 = v;
        script->pc++;
    }
    return script->pc;
}

int *ScriptOp_33(Script *script)
{
    if (((*script->pc >> 8) & 0xFF) == 5) {
        int v = func_08806D18();
        script->res = v;
        script->res2 = v;
        script->pc++;
    }
    return script->pc;
}

int *ScriptOp_Inventory(Script *script)
{
    int *a;
    int *b;
    int *c;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 1: {
        int v = Item_CountOwnedInCategory(2);
        script->res = v;
        script->res2 = v;
        script->pc++;
        break;
    }
    case 0x32: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = Inventory_GetFreeSpace(*a, *b);
        script->res = v;
        script->res2 = v;
        break;
    }
    case 0x33: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        v = Inventory_Add(*a, *b, *c);
        script->res = v;
        script->res2 = v;
        break;
    }
    case 0x34: {
        InvSlot *inv;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->res = 0;
        script->res2 = 0;
        inv = (InvSlot *)Item_GetInv(*a, *b);
        if (inv != 0) {
            script->res = inv->count;
            script->res2 = inv->count;
        }
        break;
    }
    }
    return script->pc;
}

int *ScriptOp_Money(Script *script)
{
    int *val = 0;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int r;
        script->pc = Script_ReadOpOperand(script, script->pc, &val);
        script->res = 0;
        script->res2 = 0;
        {
            int m = g_Save.money;
            // Having exactly the amount is not enough.
            r = *val < m;
        }
        script->res = r;
        script->res2 = r;
        break;
    }
    case 1:
        script->pc = Script_ReadOpOperand(script, script->pc, &val);
        g_Save.money += *val;
        break;
    case 2:
        script->pc = Script_ReadOpOperand(script, script->pc, &val);
        g_Save.money = *val;
        break;
    }
    return script->pc;
}

int *ScriptOp_AreaShape(Script *script)
{
    int *a;
    int *b;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 10:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        AreaShape_DeleteById(*a);
        break;
    case 11: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = AreaShape_RemoveGroup(*a, *b);
        script->res = v;
        script->res2 = v;
        break;
    }
    case 12:
        AreaShape_DeleteByFieldObj((FieldObj *)g_ScriptContext.object);
        script->pc++;
        break;
    case 13:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        AreaShape_SetActive(*a, *b);
        break;
    }
    return script->pc;
}

void ScriptOp_Motion59Stub(char *arg0, char *arg1)
{
}

int ScriptOp_Motion60Stub(char *arg0)
{
    return 0;
}

void ScriptOp_Motion67Stub(Script *script, RenderTask *renderTask)
{
}

void ScriptOp_Motion61Stub(Script *script, RenderTask *renderTask, int arg2, int arg3, int arg4)
{
}

void ScriptOp_Motion62Stub(Script *script, char *arg1, int arg2, int arg3)
{
}

int ScriptOp_FieldSceneStub(int *arg0, int arg1, int arg2)
{
    return 0;
}
