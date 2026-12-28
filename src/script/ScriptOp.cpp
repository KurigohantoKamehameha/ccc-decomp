#include "game/layout_res.h"
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/collision_funcs.h"
#include "game/day_funcs.h"
#include "game/dialog_box_funcs.h"
#include "game/effect.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_globals.h"
#include "game/field_status_funcs.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/game_flow_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pad_funcs.h"
#include "game/pak_funcs.h"
#include "game/portrait_funcs.h"
#include "game/pad.h"
#include "game/render_task.h"
#include "game/rng.h"
#include "game/render_task_funcs.h"
#include "game/rng.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/script_task_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vec_ops.h"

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

struct ScriptView : Script {
    ScriptView();
};

struct ScriptTaskView : ScriptTask {
    ScriptTaskView();
};

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

int *ScriptOp_Control(ScriptView *script)
{
    int *a;
    int *b;
    int *c;
    int *pc;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        script->pc = 0;
        break;
    case 1:
        script->owner->flags |= SCRIPT_FINISHED;
        script->pc = 0;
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
        script->pc = script->pc + 3;
        break;
    case 3:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->owner->varCount = *a;
        script->owner->vars = (int *)Mem_NewArray(script->owner->varCount << 2);
        memset(script->vars, 0, script->owner->varCount << 2);
        break;
    case 4:
        if (script->owner->vars) {
            if (!(script->flags & SCRIPT_KEEP_VARS))
                Mem_FreeHeap3(script->owner->vars);
            script->owner->varCount = 0;
        }
        script->pc = script->pc + 1;
        break;
    case 5: {
        ScriptTaskView *task = new ScriptTaskView;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        {
            int result = ScriptTask_LoadFile(task, (const char *)script->pc);
            script->res = result;
            script->res2 = result;
        }
        if (script->flags & SCRIPT_HAS_MATRIX) {
            task->script.flags |= SCRIPT_HAS_MATRIX;
            memcpy(task->script.mtx, script->mtx, 0x40);
            task->script.layer = script->layer;
        }
        SkipString(script);
        break;
    }
    case 6:
        if (script->timer == 0) {
            Script_ReadOpOperand(script, script->pc, &a);
            script->timer = *a;
            return 0;
        }
        if (--script->timer != 0)
            return 0;
        script->pc = script->pc + 3;
        break;
    case 7:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->owner->speed = *a;
        break;
    case 8: {
        int v = script->owner->speed;
        script->pc = script->pc + 1;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 9:
        Script_ReadOpOperand(script, script->pc, &a);
        if (ScriptTask_FindById(*a))
            return 0;
        script->pc += 3;
        break;
    case 10: {
        int i;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->subCount = *a;
        script->subs = (ScriptView *)__vec_new(0, script->subCount, sizeof(ScriptView), (void *)Script_Init);
        for (i = 0; i < script->subCount; i++) {
            script->subs[i].owner = script;
            script->subs[i].base = script->base;
        }
        break;
    }
    case 11:
        if (script->subs) {
            __vec_delete(script->subs, -1, sizeof(ScriptView), (void *)Script_Dtor, 1, 0);
            script->subs = 0;
            script->subCount = 0;
        }
        script->pc = script->pc + 1;
        break;
    case 12:
        pc = Script_ReadOpOperand(script, script->pc, &a);
        script->pc = pc;
        Script_PrepareSub(&script->owner->subs[*a], *pc);
        script->pc += 1;
        break;
    case 13:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->owner->subs[*a].pc = 0;
        script->owner->subs[*a].frameCode = 0;
        script->owner->subs[*a].drawCode = 0;
        break;
    case 14:
        pc = Script_ReadOpOperand(script, script->pc, &a);
        if (script->owner->subs[*a].pc)
            return 0;
        script->pc = pc;
        break;
    case 15: {
        int offset = script->pc[1];
        script->drawCode = (int *)(script->base + offset);
    }
        script->pc = script->pc + 2;
        break;
    case 16: {
        int offset = script->pc[1];
        script->frameCode = (int *)(script->base + offset);
    }
        script->pc = script->pc + 2;
        break;
    case 17: {
        int offset = script->pc[1];
        script->exitCode = (int *)(script->base + offset);
    }
        script->pc = script->pc + 2;
        break;
    case 18:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->owner->flags |= *a;
        break;
    case 19:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->owner->flags |= *a;
        break;
    case 20: {
        ScriptView *newScript;
        script->pc = script->pc + 1;
        newScript = new ScriptView;
        Script_LoadFile(newScript, script->str);
        script->res = (int)newScript;
        script->res2 = (int)newScript;
        SkipString(script);
        break;
    }
    case 21:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Script_Dtor((Script *)*a, 3);
        break;
    case 22:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Script_Update((Script *)*a, 1);
        break;
    case 23:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        if (*a != 0) {
            script->owner->vars = (int *)*a;
            script->owner->varCount = *b;
            script->res = 1;
            script->flags |= 0x40;
            script->res2 = 1;
        } else {
            script->owner->varCount = *c;
            script->owner->vars = (int *)Mem_NewArray(script->owner->varCount << 2);
            memset(script->vars, 0, script->owner->varCount << 2);
            script->res = 0;
            script->res2 = 0;
        }
        break;
    case 24: {
        int v;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        v = (int)script->owner->subs[*a].pc;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 25: {
        int v;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        v = script->owner->flags & *a;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 26:
        script->drawCode = 0;
        script->pc = script->pc + 1;
        break;
    case 27:
        script->frameCode = 0;
        script->pc = script->pc + 1;
        break;
    case 28:
        script->exitCode = 0;
        script->pc = script->pc + 1;
        break;
    case 50: {
        int len;
        pc = script->pc + 1;
        script->pc = pc;
        len = strlen(script->str) + 1;
        script->pc = pc + STRING_WORDS(len);
        break;
    }
    case 51:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 52:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 53:
        pc = Script_ReadOpOperand(script, script->pc, &a);
        script->pc = pc;
    case 54:
        script->pc = script->pc + 2;
        break;
    case 55:
        script->pc = script->pc + 2;
        break;
    case 98: {
        int len;
        pc = script->pc + 1;
        script->pc = pc;
        len = strlen(script->str) + 1;
        pc += STRING_WORDS(len);
        script->pc = pc;
        len = strlen(script->str) + 1;
        script->pc = pc + STRING_WORDS(len);
        break;
    }
    case 99:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 100: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = *a == *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 101: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = *a != *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 102: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = *a < *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 103: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = *a <= *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 104: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = *a > *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 105: {
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        v = *a >= *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    }
    return script->pc;
}

int *ScriptOp_Flow(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        if (script->res != 0) {
            script->pc += 2;
            return script->pc;
        }
        break;
    case 2:
        if (script->res == 0) {
            script->pc += 2;
            return script->pc;
        }
        break;
    case 3:
        if (script->res <= 0) {
            script->pc += 2;
            return script->pc;
        }
        break;
    case 4:
        if (script->res < 0) {
            script->pc += 2;
            return script->pc;
        }
        break;
    case 5:
        if (script->res >= 0) {
            script->pc += 2;
            return script->pc;
        }
        break;
    case 6:
        if (script->res > 0) {
            script->pc += 2;
            return script->pc;
        }
        break;
    case 20:
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 21:
        if (script->res != 0) {
            script->pc += 2;
            return script->pc;
        }
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 22:
        if (script->res == 0) {
            script->pc += 2;
            return script->pc;
        }
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 23:
        if (script->res <= 0) {
            script->pc += 2;
            return script->pc;
        }
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 24:
        if (script->res < 0) {
            script->pc += 2;
            return script->pc;
        }
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 25:
        if (script->res >= 0) {
            script->pc += 2;
            return script->pc;
        }
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 26:
        if (script->res > 0) {
            script->pc += 2;
            return script->pc;
        }
        script->stack[script->depth++] = script->pc + 2;
        break;
    case 30:
        if (script->depth == 0)
            return 0;
        script->depth--;
        script->pc = script->stack[script->depth];
        return script->pc;
    case 31:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (*b >= *a || *b < 0)
            script->pc += *a;
        else {
            int off = script->pc[*b];
            script->pc = (int *)(script->base + off);
        }
        return script->pc;
    case 32:
        script->pc = Script_ReadOpOperands2(script, script->pc, &c, &d);
        if (*d >= *c || *d < 0) {
            script->pc += *c;
        } else {
            script->stack[script->depth++] = script->pc + *c;
            script->pc = (int *)(script->base + script->pc[*d]);
        }
        return script->pc;
    case 33: {
        int weightSum = 0;
        int i;
        int n;
        int t;
        int *p;
        int targetOff;
        script->pc = Script_ReadOpOperand(script, script->pc, &e);
        for (i = 0; i < *e; i++)
            weightSum += script->pc[i * 2];
        Rng rng;
        int v = rng.Next() % weightSum;
        p = script->pc;
        i = 0;
        for (t = v - *p; t >= 0; t -= *p) {
            p += 2;
            i++;
        }
        n = *e;
        if (i >= n) {
            int k = n - 1;
            p = script->pc + k * 2;
        }
        targetOff = p[1];
        if (targetOff != 0)
            script->pc = (int *)(script->base + targetOff);
        else
            script->pc += n * 2;
        return script->pc;
    }
    case 34: {
        int v = script->pc[2];
        if (script->res2 != v) {
            script->pc += 3;
            return script->pc;
        }
    } break;
    case 35: {
        int v = script->pc[2];
        if (script->res2 == v) {
            script->pc += 3;
            return script->pc;
        }
    } break;
    case 36: {
        int v = script->pc[2];
        if (script->res2 <= v) {
            script->pc += 3;
            return script->pc;
        }
    } break;
    case 37: {
        int v = script->pc[2];
        if (script->res2 < v) {
            script->pc += 3;
            return script->pc;
        }
    } break;
    case 38: {
        int v = script->pc[2];
        if (v <= script->res2) {
            script->pc += 3;
            return script->pc;
        }
    } break;
    case 39: {
        int v = script->pc[2];
        if (v < script->res2) {
            script->pc += 3;
            return script->pc;
        }
    } break;
    default:
        break;
    }
    {
        int off = script->pc[1];
        script->pc = (int *)(script->base + off);
    }
    return script->pc;
}

int *ScriptOp_Memory(Script *script)
{
    int *a;
    int *b;
    float *fa;
    float *fb;
    float *fc;
    float *fd;
    float *fe;
    float *ff;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a - *b;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 1: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *b;
        script->res = value;
        *a = value;
        script->res2 = value;
        break;
    }
    case 2: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a & *b;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 3: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a & *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 4: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a | *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 5: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a ^ *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 6: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = ~*b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 7: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a + *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 8: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a - *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 9: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a * *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 10: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a / *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 11: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a % *b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 12: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int value = *a & ~*b;
        *a = value;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 13: {
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fa, (int **)&fb);
        float value = *fa + *fb;
        int intValue = (int)value;
        *fa = value;
        script->res = intValue;
        script->res2 = intValue;
        break;
    }
    case 20: {
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fc, (int **)&fd);
        int value = (int)(*fc - *fd);
        script->res = value;
        script->res2 = value;
        break;
    }
    case 21: {
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fe, (int **)&ff);
        int value = (int)*ff;
        *fe = *ff;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 22: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Rng rng;
        int value = rng.Next() % *a;
        script->res = value;
        script->res2 = value;
        break;
    }
    case 23:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        *a = *a >> *b;
        break;
    case 24:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        *a = *a << *b;
        break;
    case 25: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int lo = *a;
        int d = *b - lo;
        Rng rng;
        int value = d + rng.Next() % lo;
        script->res = value;
        script->res2 = value;
        break;
    }
    }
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
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int v = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].position[j].base = script->owner->tasks[i].position[j].current = (float)v;
        script->owner->tasks[i].position[j].flags |= 0x80000000;
        script->owner->tasks[i].flags |= 3;
        script->pc += 4;
        break;
    }
    case 1: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        RenderTask_AnimatePos(script, a, b, c, d, 0);
        script->pc += 5;
        break;
    }
    case 2: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        RenderTask_AnimatePos(script, a, b, c, d, 1);
        script->pc += 5;
        break;
    }
    case 3: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        RenderTask_AnimatePos(script, a, b, c, d, 2);
        script->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int x = Script_Arg(script, script->pc[3]);
        int y = Script_Arg(script, script->pc[4]);
        int z = Script_Arg(script, script->pc[5]);
        script->owner->tasks[i].position[j].from = (float)x;
        script->owner->tasks[i].position[j].to = (float)y;
        script->owner->tasks[i].position[j].offset = (float)z;
        script->owner->tasks[i].position[j].flags &= ~0x3F;
        script->owner->tasks[i].position[j].flags |= 0x80000008;
        script->owner->tasks[i].flags |= 1;
        script->pc += 6;
        break;
    }
    case 5: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int z = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].position[j].offset = (float)z;
        script->owner->tasks[i].position[j].flags &= ~0x3F;
        script->owner->tasks[i].position[j].flags |= 0x80000020;
        script->owner->tasks[i].flags |= 1;
        script->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int x = Script_Arg(script, script->pc[3]);
        int y = Script_Arg(script, script->pc[4]);
        int z = Script_Arg(script, script->pc[5]);
        script->owner->tasks[i].position[j].from = (float)x;
        script->owner->tasks[i].position[j].to = (float)y;
        script->owner->tasks[i].position[j].offset = (float)z / 100.0f;
        script->owner->tasks[i].position[j].flags &= ~0x3F;
        script->owner->tasks[i].position[j].flags |= 0x80000008;
        script->owner->tasks[i].flags |= 1;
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
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int v = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].scale[j].current = (float)v;
        script->owner->tasks[i].scale[j].flags &= ~7;
        script->owner->tasks[i].scale[j].flags |= 0x80000000;
        script->owner->tasks[i].flags |= 3;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 1: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        int e = Script_Arg(script, script->pc[5]);
        RenderTask_AnimateScale(script, a, b, c, d, e, 0);
        pc = script->pc + 6;
        script->pc = pc;
        break;
    }
    case 2: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        int e = Script_Arg(script, script->pc[5]);
        RenderTask_AnimateScale(script, a, b, c, d, e, 1);
        pc = script->pc + 6;
        script->pc = pc;
        break;
    }
    case 3: {
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        int e = Script_Arg(script, script->pc[5]);
        RenderTask_AnimateScale(script, a, b, c, d, e, 2);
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
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int v = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].rotation[j].current = (float)v;
        script->owner->tasks[i].rotation[j].flags &= ~0xF;
        script->owner->tasks[i].rotation[j].flags |= 0x80000000;
        script->owner->tasks[i].flags |= 3;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int v = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].rotation[j].from = (float)v;
        script->owner->tasks[i].rotation[j].flags &= ~0xF;
        script->owner->tasks[i].rotation[j].flags |= 0x80000001;
        script->owner->tasks[i].flags |= 1;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    case 2: {
        int angle = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        RenderTask_AnimateRot(script, angle, b, c, d, 1);
        pc = script->pc + 5;
        script->pc = pc;
        break;
    }
    case 3: {
        int angle = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        RenderTask_AnimateRot(script, angle, b, c, d, 2);
        pc = script->pc + 5;
        script->pc = pc;
        break;
    }
    case 4: {
        int angle = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        int c = Script_Arg(script, script->pc[3]);
        int d = Script_Arg(script, script->pc[4]);
        RenderTask_AnimateRot(script, angle, b, c, d, 3);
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
        ((MobPart *)script->owner->tasks)[i].flags |= 1;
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
        ((MobPart *)script->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)script->owner->tasks)[i].colorFlags |= 1;
        ((MobPart *)script->owner->tasks)[i].flags |= 1;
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
        ((MobPart *)script->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)script->owner->tasks)[i].colorFlags |= 2;
        ((MobPart *)script->owner->tasks)[i].flags |= 1;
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
        ((MobPart *)script->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)script->owner->tasks)[i].colorFlags |= 8;
        ((MobPart *)script->owner->tasks)[i].flags |= 1;
        pc = script->pc + 4;
        script->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_Motion(Script *script)
{
    int x;
    int y;
    int *a;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        script->owner->tasks[i].type = x;
        script->pc += 3;
        break;
    }
    case 1: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        script->owner->tasks[i].type = x;
        {
            int off = script->pc[3];
            script->owner->tasks[i].data = (script->base + off);
        }
        script->pc += 4;
        break;
    }
    case 2: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        y = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].type = x;
        script->owner->tasks[i].param = (TextScroll *)y;
        script->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(script, script->pc[1]);
        int v;
        x = Script_Arg(script, script->pc[2]);
        y = Script_Arg(script, script->pc[3]);
        v = Script_Arg(script, script->pc[4]);
        script->owner->tasks[i].type = x;
        script->owner->tasks[i].param = (TextScroll *)y;
        script->owner->tasks[i].param2 = v;
        script->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        script->owner->tasks[i].param = (TextScroll *)x;
        script->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        script->owner->tasks[i].param2 = x;
        script->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        script->owner->tasks[i].param3 = x;
        script->pc += 3;
        break;
    }
    case 7: {
        int i = Script_Arg(script, script->pc[1]);
        {
            int off = script->pc[2];
            script->owner->tasks[i].param = (TextScroll *)(script->base + off);
        }
        script->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(script, script->pc[1]);
        {
            int off = script->pc[2];
            script->owner->tasks[i].param2 = (int)(script->base + off);
        }
        script->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(script, script->pc[1]);
        {
            int off = script->pc[2];
            script->owner->tasks[i].param3 = (int)(script->base + off);
        }
        script->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(script, script->pc[1]);
        {
            int off = script->pc[2];
            script->owner->tasks[i].data = (script->base + off);
        }
        script->pc += 3;
        break;
    }
    case 11: {
        int i;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        i = Script_Arg(script, *script->pc);
        {
            int off = *a;
            script->owner->tasks[i].data = script->base + off;
        }
        script->pc += 1;
        break;
    }
    case 12: {
        int i = Script_Arg(script, script->pc[1]);
        script->owner->tasks[i].data = 0;
        script->pc += 2;
        break;
    }
    case 50: {
        int i = Script_Arg(script, script->pc[1]);
        int count;
        TextScroll *scroll;
        script->owner->tasks[i].type = 9;
        {
            int off = script->pc[2];
            script->owner->tasks[i].data = (script->base + off);
        }
        {
            int off = script->pc[3];
            script->owner->tasks[i].param = (TextScroll *)(script->base + off);
        }
        scroll = (TextScroll *)(script->owner->tasks[i].param);
        count = 0;
        scroll->position = 0;
        Text_Parse((char *)(script->owner->tasks[i].data), scroll->width, scroll->height, scroll->wrap, -1, 0, &count,
            0, 0, 0, 10);
        script->res = count;
        script->res2 = count;
        script->pc += 4;
        break;
    }
    case 51: {
        int i = Script_Arg(script, script->pc[1]);
        int result = TextTask_GetPos(&script->owner->tasks[i]);
        script->res = result;
        script->res2 = result;
        script->pc += 2;
        break;
    }
    case 52: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        TextTask_SetFadeSpan(&script->owner->tasks[i], x);
        script->pc += 3;
        break;
    }
    case 53: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        TextTask_SetCharDelay(&script->owner->tasks[i], x);
        script->pc += 3;
        break;
    }
    case 54: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        TextTask_SetPos(&script->owner->tasks[i], x);
        script->pc += 3;
        break;
    }
    case 55: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        TextTask_SetWrap(&script->owner->tasks[i], x);
        script->pc += 3;
        break;
    }
    case 56: {
        int i = Script_Arg(script, script->pc[1]);
        int count;
        TextScroll *scroll;
        {
            int off = script->pc[2];
            script->owner->tasks[i].param = (TextScroll *)(script->base + off);
        }
        scroll = (TextScroll *)(script->owner->tasks[i].param);
        count = 0;
        scroll->position = 0;
        Text_Parse((char *)(script->owner->tasks[i].data), scroll->width, scroll->height, scroll->wrap, -1, 0, &count,
            0, 0, 0, 10);
        script->res = count;
        script->res2 = count;
        script->pc += 3;
        break;
    }
    case 57: {
        int count;
        x = Script_Arg(script, script->pc[2]);
        count = 0;
        {
            int off = script->pc[1];
            Text_Parse(script->base + off, 14, 14, x, -1, 0, &count, 0, 0, 0, 10);
        }
        script->res = count;
        script->res2 = count;
        script->pc += 3;
        break;
    }
    case 58: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        TextTask_SetAlign(&script->owner->tasks[i], x);
        script->pc += 3;
        break;
    }
    case 59: {
        int o1 = script->pc[1];
        ScriptOp_Motion59Stub(script->base + o1, script->base + script->pc[2]);
    }
        script->pc += 3;
        break;
    case 60: {
        int off = script->pc[1];
        int result = ScriptOp_Motion60Stub(script->base + off);
        script->res = result;
        script->res2 = result;
        script->pc += 2;
        break;
    }
    case 61: {
        int i = Script_Arg(script, script->pc[1]);
        int v;
        x = Script_Arg(script, script->pc[2]);
        y = Script_Arg(script, script->pc[3]);
        v = Script_Arg(script, script->pc[4]);
        ScriptOp_Motion61Stub(script, &script->owner->tasks[i], x, y, v);
        script->pc += 5;
        break;
    }
    case 62: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        y = Script_Arg(script, script->pc[3]);
        ScriptOp_Motion62Stub(script, (char *)(script->owner->tasks[i].data), x, y);
        script->pc += 4;
        break;
    }
    case 63: {
        int i = Script_Arg(script, script->pc[1]);
        int result = RenderTask_GetMobId(&script->owner->tasks[i]);
        script->res = result;
        script->res2 = result;
        script->pc += 2;
        break;
    }
    case 64: {
        int i = Script_Arg(script, script->pc[1]);
        float fx, fy;
        x = Script_VarIndex(script, script->pc[2]);
        y = Script_VarIndex(script, script->pc[3]);
        DialogBox_DrawFullScreenArrow(script, (Item *)&script->owner->tasks[i], &fx, &fy);
        script->owner->vars[x] = (int)fx;
        script->owner->vars[y] = (int)fy;
        script->pc += 4;
        break;
    }
    case 65: {
        int i = Script_Arg(script, script->pc[1]);
        x = Script_Arg(script, script->pc[2]);
        y = Script_Arg(script, script->pc[3]);
        TextTask_SetSize(&script->owner->tasks[i], x, y);
        script->pc += 4;
        break;
    }
    case 66: {
        int off = script->pc[1];
        ScreenFilter_Set((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 67: {
        int i = Script_Arg(script, script->pc[1]);
        ScriptOp_Motion67Stub(script, &script->owner->tasks[i]);
        script->pc += 2;
        break;
    }
    case 68: {
        int i = Script_Arg(script, script->pc[1]);
        MessageSpeed_GetRates(&x, &y);
        TextTask_SetFadeSpan(&script->owner->tasks[i], x);
        script->pc += 2;
        break;
    }
    case 69: {
        int i = Script_Arg(script, script->pc[1]);
        MessageSpeed_GetRates(&x, &y);
        TextTask_SetCharDelay(&script->owner->tasks[i], y);
        script->pc += 2;
        break;
    }
    case 70: {
        int i = Script_Arg(script, script->pc[1]);
        RenderTask *rows;
        RenderTask *task;
        TextScroll *scroll, *otherScroll;
        int *p;
        x = Script_Arg(script, script->pc[2]);
        rows = script->owner->tasks;
        task = &rows[i];
        scroll = (TextScroll *)task->param;
        otherScroll = (TextScroll *)rows[x].param;
        if (scroll && otherScroll) {
            int w1, w2;
            Text_Parse((char *)task->data, scroll->width, scroll->height, scroll->wrap, -1, &w1, 0, 0, 0, 0, 10);
            Text_Parse((char *)(script->owner->tasks[x].data), otherScroll->width, otherScroll->height,
                otherScroll->wrap, -1, &w2, 0, 0, 0, 0, 10);
            int b = w2 < w1;
            p = script->pc + 3;
            script->res2 = b ? (script->res = w1) : (script->res = w2);
        } else {
            script->res = 0;
            script->res2 = 0;
            p = script->pc + 3;
        }
        script->pc = p;
        break;
    }
    case 71: {
        int i = Script_Arg(script, script->pc[1]);
        DialogBox_SetOutline(i);
        script->pc += 2;
        break;
    }
    }
    return script->pc;
}

int *ScriptOp_ExtData(Script *script)
{
    int *pc;
    Vec3A v;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int a = Script_Arg(script, script->pc[1]);
        int b = Script_Arg(script, script->pc[2]);
        LayoutRes_Load((const char *)(script->pc + 3), a, (void *)b);
        pc = script->pc;
        n = strlen((const char *)(pc + 3)) + 1;
        pc += STRING_WORDS(n) + 3;
        script->pc = pc;
        break;
    }
    case 1:
        LayoutRes_Unload(Script_Arg(script, script->pc[1]));
        script->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        int b = Script_Arg(script, script->pc[3]);
        script->owner->tasks[i].type = 10;
        script->owner->tasks[i].data = LayoutRes_Get(a, b);
        script->owner->tasks[i].param = 0;
        if (a == 0x34 || a == 0x35)
            script->owner->tasks[i].type = 0x1D;
        script->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        Script *data = (Script *)script->owner->tasks[i].data;
        if (data)
            LayoutRes_ReturnCopy(a, (Script *)data);
        script->pc += 3;
        break;
    }
    case 4: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        Mob_SetFrame((Script *)script->owner->tasks[i].data, a);
        script->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        Mob_SetPriority((Script *)script->owner->tasks[i].data, a);
        script->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int a = Script_Arg(script, script->pc[3]);
        ((Script *)script->owner->tasks[i].data)->tasks[j].link = a;
        script->pc += 4;
        break;
    }
    case 7: {
        int i = Script_Arg(script, script->pc[1]);
        int x = Script_Arg(script, script->pc[2]);
        int y = Script_Arg(script, script->pc[3]);
        int z = Script_Arg(script, script->pc[4]);
        Script *data = (Script *)script->owner->tasks[i].data;
        v.x = (float)x;
        v.y = (float)y;
        v.z = (float)z;
        Mob_MoveRootParts((Script *)data, &v);
        script->pc += 5;
        break;
    }
    case 8: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        Script_Arg(script, script->pc[3]);
        ((Script *)script->owner->tasks[i].data)->tasks[j].flags |= 0x400;
        script->pc += 4;
        break;
    }
    case 9: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        Script_Arg(script, script->pc[3]);
        ((Script *)script->owner->tasks[i].data)->tasks[j].flags &= ~0x400;
        script->pc += 4;
        break;
    }
    case 10: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        int b = Script_Arg(script, script->pc[3]);
        int c = Script_Arg(script, script->pc[4]);
        Mob_SetPartImage((Script *)script->owner->tasks[i].data, a, b, c);
        script->pc += 5;
        break;
    }
    case 11: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        int b = Script_Arg(script, script->pc[3]);
        Mob_SetPartFrame((Script *)script->owner->tasks[i].data, a, b);
        script->pc += 4;
        break;
    }
    case 12: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        Mob_SetPartFlags((Script *)script->owner->tasks[i].data, a);
        script->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        Mob_ClearPartFlags((Script *)script->owner->tasks[i].data, a);
        script->pc += 3;
        break;
    }
    case 14: {
        int n = Script_Arg(script, script->pc[1]);
        if (g_ScriptContext.extData->partNames == 0) {
            g_ScriptContext.extData->partNames = (char *)Mem_NewArray(n << 5);
            memset(g_ScriptContext.extData->partNames, 0, n << 5);
        }
        script->pc += 2;
        break;
    }
    case 15: {
        int n;
        int i = Script_Arg(script, script->pc[1]);
        strcpy(g_ScriptContext.extData->partNames + i * 32, (const char *)(script->pc + 2));
        pc = script->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += STRING_WORDS(n) + 2;
        script->pc = pc;
        break;
    }
    }
    return script->pc;
}

int *ScriptOp_MobCtrl(Script *script)
{
    int *pc;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int v = Script_Arg(script, script->pc[1]);
        ResTable_Add((const char *)(script->pc + 2), v);
        pc = script->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += STRING_WORDS(n) + 2;
        script->pc = pc;
        break;
    }
    case 1:
        ResTable_Remove(Script_Arg(script, script->pc[1]));
        script->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(script, script->pc[1]);
        int v = Script_Arg(script, script->pc[2]);
        Script *data = (Script *)script->owner->tasks[i].data;
        script->owner->tasks[i].param = Mob_CreateOrFail(v, data, data->taskCount, 0, 0);
        script->pc += 3;
        break;
    }
    case 3: {
        int i = Script_Arg(script, script->pc[1]);
        Mob *mob = ((Mob *)script->owner->tasks[i].param);
        if (mob) {
            Mob_Delete(mob);
            script->owner->tasks[i].param = 0;
        }
        script->pc += 2;
        break;
    }
    case 4: {
        int i = Script_Arg(script, script->pc[1]);
        int j = Script_Arg(script, script->pc[2]);
        int v = Script_Arg(script, script->pc[3]);
        ((Mob *)script->owner->tasks[i].param)->packs[j] = v;
        script->pc += 4;
        break;
    }
    case 5: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        int on = Script_Arg(script, script->pc[3]);
        Mob *mob = ((Mob *)script->owner->tasks[i].param);
        Mob_Play(mob, -1, a, 0);
        if (on)
            mob->flags |= 1;
        else
            mob->flags &= ~1;
        script->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(script, script->pc[1]);
        RenderTask *task = &script->owner->tasks[i];
        Mob *param = (Mob *)task->param;
        if (task->frame == -1) {
            script->pc += 2;
            return 0;
        }
        if (!(param->flags & 1) && !(param->flags & 2))
            return 0;
        script->pc += 2;
        break;
    }
    case 7: {
        int i = Script_Arg(script, script->pc[1]);
        unsigned int v = Script_Arg(script, script->pc[2]);
        ((Mob *)script->owner->tasks[i].param)->flags |= v;
        script->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(script, script->pc[1]);
        unsigned int v = Script_Arg(script, script->pc[2]);
        ((Mob *)script->owner->tasks[i].param)->flags &= ~v;
        script->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(script, script->pc[1]);
        int v = Script_Arg(script, script->pc[2]);
        Mob_SetTime(((Mob *)script->owner->tasks[i].param), v);
        script->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(script, script->pc[1]);
        int v = Script_Arg(script, script->pc[2]);
        ((Mob *)script->owner->tasks[i].param)->step = v;
        script->pc += 3;
        break;
    }
    case 11: {
        int i = Script_Arg(script, script->pc[1]);
        Mob *mob = ((Mob *)script->owner->tasks[i].param);
        script->res = 1;
        script->res2 = 1;
        if (!(mob->flags & 1) && !(mob->flags & 2)) {
            script->res = 0;
            script->res2 = 0;
        }
        script->pc += 2;
        break;
    }
    case 12: {
        int i = Script_Arg(script, script->pc[1]);
        int a = Script_Arg(script, script->pc[2]);
        int on = Script_Arg(script, script->pc[3]);
        Mob *mob = ((Mob *)script->owner->tasks[i].param);
        if (mob->animIndex != a) {
            Mob_Play(mob, -1, a, 0);
            if (on)
                mob->flags |= 1;
            else
                mob->flags &= ~1;
        }
        script->pc += 4;
        break;
    }
    }
    return script->pc;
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
        if (state == 0 || state == 1)
            result = 1;
        result = (unsigned char)result;
        script->res = result;
        script->res2 = result;
        break;
    }
    case 1: {
        int result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = (unsigned char)(g_Pad.btn[*a].pressed == 0);
        script->res = result;
        script->res2 = result;
        break;
    }
    case 2: {
        int state, result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        state = g_Pad.btn[*a].pressed;
        result = 0;
        if (state == 2 || state == 3)
            result = 1;
        result = (unsigned char)result;
        script->res = result;
        script->res2 = result;
        break;
    }
    case 3: {
        int result;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = (unsigned char)(g_Pad.btn[*a].pressed == 2);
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
        File_Free((void *)(g_FieldObjScripts[g_ScriptContext.object->scriptId].vars[*a]));
        pc = script->pc;
        break;
    case 0x14:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Collision_Delete((Collision *)*a);
        pc = script->pc;
        break;
    case 0x15:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Collision_SetEnabled((Collision *)*a, *b != 0);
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
        Pak_Release((int)(pc + 1));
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
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), 1);
        script->pc++;
        break;
    case 1:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), 0);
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
        int a = pc[1];
        int b = pc[2];
        int c = pc[3];
        g_GameState.nextState = 2;
        g_GameState.demoId = a;
        g_GameState.nextArea = b;
        g_GameState.entryPoint = c;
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

inline void PlayVoice(Sound *sound, int id, int ch, unsigned char z, int x, int y)
{
    Sound_PlayVoice((Sound *)sound, id, ch, z, x, y);
}

int *ScriptOp_Sound(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int result;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        int channel = *a;
        Atrac *channels = g_Sound->channels;
        if (channels[channel].voiceId != *b) {
            PlayVoice(g_Sound, *b, channel, 0, *c, *d);
        } else {
            int v = *d;
            Sound_ApplyStreamVolume((Sound *)g_Sound, *b, v);
        }
        break;
    }
    case 1: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_StopVoice((Sound *)g_Sound, x, y);
        break;
    }
    case 4: {
        int x;
        int *pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        if (Sound_IsStreamPlaying((Sound *)g_Sound, x) == 1)
            return 0;
        script->pc = pc;
        break;
    }
    case 5: {
        int x;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        result = Sound_IsStreamPlaying((Sound *)g_Sound, x);
        script->res = result;
        script->res2 = result;
        break;
    }
    case 6: {
        int x, y, z;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        {
            unsigned char q = 0;
            Sound_PlayVoice(g_Sound, x, 1, q, y, z);
        }
        break;
    }
    case 7: {
        int x, y, z;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        {
            unsigned char q = 0;
            Sound_PlayVoice(g_Sound, x, 0, q, y, z);
        }
        break;
    }
    case 20: {
        int x;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        result = Sound_LoadBank((Sound *)g_Sound, x);
        script->res = result;
        script->res2 = result;
        break;
    }
    case 21: {
        int x;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        result = Sound_FreeBank((Sound *)g_Sound, x);
        script->res = result;
        script->res2 = result;
        break;
    }
    case 22: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        {
            unsigned char q = 0;
            result = Sound_PlaySe((Sound *)g_Sound, x, 0, y, q, 0, 0x7F, 0x40);
        }
        script->res = result;
        script->res2 = result;
        break;
    }
    case 23: {
        int x;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        Sound_ReleaseSe((int)g_Sound, x, 0);
        break;
    }
    case 24: {
        int x, y, w;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        w = *script->pc;
        {
            unsigned char q = 0;
            result = Sound_PlaySe((Sound *)g_Sound, x, 0, y, q, w, 0x7F, 0x40);
        }
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    }
    case 25: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_ReleaseSe((int)g_Sound, x, y);
        break;
    }
    case 26: {
        int x;
        int *pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        if (SeVoice_IsPlaying(x) == 1)
            return 0;
        script->pc = pc;
        break;
    }
    case 27: {
        int x;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        x = *a;
        {
            unsigned char q = 0;
            result = Sound_PlaySeIndex((Sound *)g_Sound, x, q, 0, 0x7F, 0x40);
        }
        script->res = result;
        script->res2 = result;
        break;
    }
    case 30:
        if (g_Sound)
            Sound_SilenceStreams((Sound *)g_Sound);
        script->pc += 1;
        break;
    case 31:
        Sound_ReleaseAllBanks((Sound *)g_Sound);
        script->pc += 1;
        break;
    case 32: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_ApplyStreamVolume((Sound *)g_Sound, x, y);
        break;
    }
    case 33: {
        int x, y, z;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        Sound_SetStreamVolume((int)g_Sound, x, y, z);
        break;
    }
    case 34: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        {
            unsigned char q = 0;
            result = Sound_PlaySeIndex((Sound *)g_Sound, x, q, y, 0x7F, 0x40);
        }
        script->res = result;
        script->res2 = result;
        break;
    }
    case 35:
        if (g_Save.config.voiceEnabled != 0) {
            int off = script->pc[1];
            int v = *(int *)(script->base + off);
            if (v != -1) {
                int id;
                if (Pak_PendingCount())
                    return 0;
                id = Save_SelectByPlayer(v);
                {
                    unsigned char q = 0;
                    Sound_PlayVoice(g_Sound, id, 1, q, 0, 0x7F);
                }
            }
        }
        script->pc += 2;
        break;
    case 36: {
        int one = 1;
        if (Sound_GetAt3State(one) == 1)
            return 0;
        script->pc += 1;
        break;
    }
    case 37:
        Sound_StopStream((Sound *)g_Sound);
        script->pc += 1;
        break;
    case 38: {
        int x, y;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        x = *a;
        y = *b;
        {
            unsigned char q = 0;
            Sound_QueueSe((Sound *)g_Sound, x, y, q, 0, 0x7F, 0x40);
        }
        break;
    }
    case 39: {
        int *e;
        int x, y, z;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        x = *a;
        y = *b;
        z = *e;
        Sound_FadeSeVolume((Sound *)g_Sound, (void *)x, y, z);
        break;
    }
    case 40: {
        int *f;
        int *g;
        int *h;
        int x, y, z;
        script->pc = Script_ReadOpOperands2(script, script->pc, &f, &g);
        script->pc = Script_ReadOperand(script, script->pc, &h);
        x = *f;
        z = *h;
        y = *g;
        {
            unsigned char q = 0;
            result = Sound_PlaySeIndex((Sound *)g_Sound, x, q, z, y, 0x40);
        }
        script->res = result;
        script->res2 = result;
        break;
    }
    case 41:
        Sound_StopStream((Sound *)g_Sound);
        script->pc += 1;
        break;
    }
    return script->pc;
}

void ScriptOp_PlayMotionOf(Script *script, int on, int keep, int two)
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
    if (two) {
        tgt = Actor_FindByName(script->str);
        if (!tgt)
            tgt = act;
        p = script->str;
        n = strlen(p) + 1;
        script->pc = (int *)p + STRING_WORDS(n);
    }
    if (act) {
        act->flags |= 8;
        if (on)
            *((unsigned int *)act->motionSet) |= 1;
        else
            *((unsigned int *)act->motionSet) &= ~1;
        if (!keep)
            *((unsigned int *)act->motionSet) &= ~4;
        Actor_PlayMotionOf(act, tgt, *a, *b, 0.0f);
        *((unsigned int *)act->motionSet) |= 4;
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
        v = AreaShape_RemoveGroup((void *)*a, *b);
        script->res = v;
        script->res2 = v;
        break;
    }
    case 12:
        AreaShape_DeleteByFieldObj(((int)g_ScriptContext.object));
        script->pc++;
        break;
    case 13:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        AreaShape_SetActive(*a, *b);
        break;
    }
    return script->pc;
}

inline void SetCamAnimLoop(bool loop)
{
    g_Camera->camAnimLoop = loop;
}

#define SKIP_STR1()                                                                                                    \
    do {                                                                                                               \
        int n_;                                                                                                        \
        script->pc = AFTER_STRING(script->pc, n_ = strlen(script->str + 4) + 1, 1);                                    \
    } while (0)

int *ScriptOp_Event(Script *script)
{
    int *event;
    int *pc;
    int v;
    int id;
    int *name;
    char path[256];
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_Setup(script->pc[1]);
        script->pc += 2;
        break;
    case 1:
        if (Event_Get())
            return 0;
        script->pc += 1;
        break;
    case 2:
        event = (int *)Event_Get();
        if (event) {
            Event_LoadPak((Event *)event, script->pc + 1);
            Event_SetActive(1);
        }
        {
            int n;
            script->pc = AFTER_STRING(script->pc, n = strlen(script->str + 4) + 1, 1);
        }
        break;
    case 3:
        event = (int *)Event_Get();
        if (!event)
            break;
        switch (*event) {
        case 1:
        case 2:
            return 0;
        case 4:
            script->pc += 1;
            break;
        }
        break;
    case 4:
        event = (int *)Event_Get();
        if (event)
            Event_PlayModels((Event *)event);
        script->pc += 1;
        break;
    case 5:
        event = (int *)Event_Get();
        if (event) {
            if (!Event_AreModelsDone((Event *)event))
                return 0;
        }
        script->pc += 1;
        break;
    case 6:
        event = (int *)Event_Get();
        if (event)
            Event_ReleaseModels((Event *)event);
        script->pc += 1;
        break;
    case 7: {
        v = script->pc[2];
        event = (int *)Event_Get();
        if (event)
            Event_PlayCamera((Event *)event, v);
        script->pc += 3;
        break;
    }
    case 8: {
        Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
        if (actor) {
            memset(path, 0, 0xFF);
            if (actor->variant >= 0)
                sprintf(path, "chr/%s/0006_%d.mob", Chara_GetSlot(actor->id), actor->variant);
            else
                sprintf(path, "chr/%s/0006.mob", Chara_GetSlot(actor->id));
            CharaData_Find(actor->id);
            {
                int pak = (int)MotionPak_Load(path, 0);
                MotionSet_SetPak(((MotionSet *)actor->motionSet), 5, pak);
            }
        }
        SKIP_STR1();
        break;
    }
    case 9: {
        Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
        if (actor) {
            MotionPak *pak = (MotionPak *)actor->motionSet->paks[5];
            if (pak) {
                MotionPak_Release(pak);
                actor->motionSet->paks[5] = 0;
            }
        }
        SKIP_STR1();
        break;
    }
    case 10: {
        v = script->pc[2];
        event = (int *)Event_Get();
        if (event)
            Event_ShowPicture((Event *)event, v);
        script->pc += 3;
        break;
    }
    case 11: {
        v = script->pc[2];
        event = (int *)Event_Get();
        if (event)
            Event_HidePicture((Event *)event, v);
        script->pc += 3;
        break;
    }
    case 12: {
        Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
        if (actor)
            Portrait_LoadEvent(actor->id, 0, actor->variant);
        SKIP_STR1();
        break;
    }
    case 13: {
        Actor *actor = Actor_FindByName((const char *)(script->pc + 1));
        if (actor)
            Portrait_FreeEvent(actor->id);
        SKIP_STR1();
        break;
    }
    case 14:
        Event_Get();
        script->pc += 1;
        break;
    case 15: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_FormatPakName((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 16: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_RequestCharaPak((Event *)event, v, 0, -1, 0);
        script->pc += 2;
        break;
    }
    case 17: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_RequestSakuraPak((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 18: {
        int v = script->pc[1];
        script->pc += 2;
        Actor *actor = Actor_FindByName((const char *)script->pc);
        event = (int *)Event_Get();
        if (event) {
            if (actor) {
                Vec3A pos;
                Vec3A dir;
                Vec3A fwd;
                Actor_GetPos(actor, &pos);
                {
                    MatrixRows *rows = (MatrixRows *)&actor->model.matrix;
                    float x = rows->forward.x;
                    float y = rows->forward.y;
                    float z = rows->forward.z;
                    dir.x = x;
                    dir.y = y;
                    dir.z = z;
                }
                fwd.x = 0.0f;
                fwd.y = 0.0f;
                fwd.z = 1.0f;
                Event_PlayCameraAt((Event *)event, v, (Vec3W *)&pos, Vec3_YawDiff(&fwd, &dir));
            }
        }
        SKIP_STR1();
        break;
    }
    case 19: {
        int *p = script->pc;
        int x = p[1];
        int y = p[2];
        int z = p[3];
        g_GameState.screenParams[7] = x;
        g_GameState.screenParams[8] = y;
        g_GameState.screenParams[9] = z;
    }
        script->pc += 4;
        break;
    case 20: {
        int *p = script->pc;
        int x = p[1];
        float y = ((float *)p)[2];
        int z = p[3];
        g_GameState.screenParams[4] = x;
        g_GameState.screenParams[5] = (int)y;
        g_GameState.screenParams[6] = z;
    }
        script->pc += 4;
        break;
    case 21: {
        int *p = script->pc;
        int x = p[1];
        int y = p[2];
        int z = p[3];
        int w = p[4];
        g_GameState.screenParams[0] = x;
        g_GameState.screenParams[1] = y;
        g_GameState.screenParams[2] = z;
        g_GameState.screenParams[3] = w;
    }
        script->pc += 5;
        break;
    case 22:
        event = (int *)Event_Get();
        if (event)
            Event_DisableActors((Event *)event);
        script->pc += 1;
        break;
    case 23: {
        name = script->pc + 1;
        int n;
        script->pc += STRING_WORDS(n = strlen((const char *)name) + 1);
        int v = script->pc[1];
        id = Chara_FindIdByName((const char *)name);
        event = (int *)Event_Get();
        if (event)
            Event_AddActor((Event *)event, id, v);
        script->pc += 2;
        break;
    }
    case 24:
        ActorMgr_ClearEventMotions();
        script->pc += 1;
        break;
    case 25: {
        int ids[3];
        int i, j;
        int on = 0;
        ids[0] = 0x11F4000;
        ids[1] = 0x11F4001;
        ids[2] = 0x11F4002;
        for (i = 0; i < 3; i++) {
            for (j = 0;; j++) {
                Effect *effect;
                if (j >= FieldEffect_CountById(ids[i]))
                    break;
                effect = FieldEffect_GetById(ids[i], j);
                if (effect)
                    effect->flags = (effect->flags & ~0x400) | (on << 10);
            }
        }
        script->pc += 1;
        break;
    }
    case 26: {
        int ids[3];
        int i, j;
        int on = 1;
        ids[0] = 0x11F4000;
        ids[1] = 0x11F4001;
        ids[2] = 0x11F4002;
        for (i = 0; i < 3; i++) {
            for (j = 0;; j++) {
                Effect *effect;
                if (j >= FieldEffect_CountById(ids[i]))
                    break;
                effect = FieldEffect_GetById(ids[i], j);
                if (effect)
                    effect->flags = (effect->flags & ~0x400) | (on << 10);
            }
        }
        script->pc += 1;
        break;
    }
    case 27: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_RequestServantExPak((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 28:
        event = (int *)Event_Get();
        if (!event)
            break;
        switch (*event) {
        case 1:
        case 2:
            return 0;
        case 4:
            script->pc += 1;
            break;
        }
        break;
    case 29: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_ReloadServant((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 30: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_ReloadServantEx((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 31:
        event = (int *)Event_Get();
        if (event) {
            if (!Event_LoadMapTextures(event))
                return 0;
            script->pc += 1;
        } else {
            script->pc += 1;
        }
        break;
    case 32: {
        v = script->pc[2];
        event = (int *)Event_Get();
        if (event)
            Event_SetPictureNegatePriority(event, v);
        script->pc += 3;
        break;
    }
    case 33: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_RequestPlayerPak((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 34: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event)
            Event_RequestServantPak((Event *)event, v);
        script->pc += 2;
        break;
    }
    case 35:
        event = (int *)Event_Get();
        if (event)
            Event_SetKeepActorsVisible((Event *)event, 1);
        script->pc += 1;
        break;
    case 36: {
        v = script->pc[1];
        if (Event_Get())
            SetCamAnimLoop(v != 0);
        script->pc += 2;
        break;
    }
    case 37: {
        v = script->pc[1];
        event = (int *)Event_Get();
        if (event) {
            if (v == 0)
                Event_ShowActors(event);
            else
                Event_HideActors((int)event);
        }
        script->pc += 2;
        break;
    }
    case 38:
        event = (int *)Event_Get();
        if (event)
            Event_SetReplaceNextPak((Event *)event);
        script->pc += 1;
        break;
    case 39: {
        int i;
        for (i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].link;
            ActorLink *node;
            for (node = head->next; node != head; node = node->next) {
                if (node->actor)
                    node->actor->assetFlags |= 8;
            }
        }
        script->pc += 1;
        break;
    }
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
