#include "game/layout_res.h"
#include "game/actor_flag_groups.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/battle_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/collision_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/day_funcs.h"
#include "game/design_data_funcs.h"
#include "game/dialog_box_funcs.h"
#include "game/dialog_funcs.h"
#include "game/dlist.h"
#include "game/dungeon_damage_funcs.h"
#include "game/effect.h"
#include "game/enemy_id_funcs.h"
#include "game/event_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_status_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/game_flow_funcs.h"
#include "game/game_state_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_part.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set.h"
#include "game/motion_set_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pad_funcs.h"
#include "game/pak_funcs.h"
#include "game/player_funcs.h"
#include "game/portrait_funcs.h"
#include "game/proc_funcs.h"
#include "game/pad.h"
#include "game/cam_track.h"
#include "game/design_parts.h"
#include "game/dungeon_map.h"
#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/field_scene.h"
#include "game/model_ops.h"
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
#include "game/script.h"
#include "game/script_context.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/script_state.h"
#include "game/script_task_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"
#include "game/treasure_funcs.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern void __vec_delete(void *, int, int, void *, int, int);
extern char D_08A1D950[1];
extern char D_08A1D95C[1];
extern int func_08806D18(void);
extern char D_08A1F270[1];
extern char D_08A1F284[1];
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
        DialogBox_DrawFullScreenArrow(script, (Item *)(&script->owner->tasks[i]), &fx, &fy);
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
        Mob *m = ((Mob *)script->owner->tasks[i].param);
        if (m) {
            Mob_Delete(m);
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
        Mob *m = ((Mob *)script->owner->tasks[i].param);
        Mob_Play(m, -1, a, 0);
        if (on)
            m->flags |= 1;
        else
            m->flags &= ~1;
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
        Mob *m = ((Mob *)script->owner->tasks[i].param);
        script->res = 1;
        script->res2 = 1;
        if (!(m->flags & 1) && !(m->flags & 2)) {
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
        Mob *m = ((Mob *)script->owner->tasks[i].param);
        if (m->animIndex != a) {
            Mob_Play(m, -1, a, 0);
            if (on)
                m->flags |= 1;
            else
                m->flags &= ~1;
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
            sprintf(buf, D_08A1D950, g_Save.chapter);
        else
            sprintf(buf, D_08A1D95C, n);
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
        if (SaveDialog_GetResult((SaveDialog *)(((SaveDialogTask *)g_SystemDialog->saveDialog)->dialog), 0) == 0) {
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
    Sound_PlayVoice((SoundView *)sound, id, ch, z, x, y);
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
            Sound_PlayVoice((SoundView *)g_Sound, x, 1, q, y, z);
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
            Sound_PlayVoice((SoundView *)g_Sound, x, 0, q, y, z);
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
                    Sound_PlayVoice((SoundView *)g_Sound, id, 1, q, 0, 0x7F);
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

struct GameCameraView : GameCamera {
    void Set560(bool b) { camAnimPaused = b; }
};

inline void ParamsSub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

inline void ParamsNormalize(Vec3Copy &o, const Vec3Copy &v)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &v);
    o = r;
}

inline bool Check()
{
    CamAnim *camAnim = (CamAnim *)g_Camera->camAnim;
    if (camAnim)
        return (float)camAnim->length <= g_Camera->camAnimTime;
    return true;
}

int *ScriptOp_Params(Script *script)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        g_Camera->eye = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 1: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        g_Camera->target = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 2:
        GameCamera_SetFov(g_Camera, ((float *)script->pc)[1] * 0.017453292f);
        g_Camera->flags |= 0x20;
        script->pc += 2;
        break;
    case 3: {
        float a = ((float *)script->pc)[1];
        Vec3Copy d;
        Vec3Copy n;
        ParamsSub(d, *(Vec3Copy *)&g_Camera->target, *(Vec3Copy *)&g_Camera->eye);
        ParamsNormalize(n, d);
        GameCamera_Dolly(g_Camera, (Vec3A *)(&n), a);
        script->pc += 2;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        (*(Vec3WA *)&g_Camera->moveFromEye) = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 6: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        (*(Vec3WA *)&g_Camera->moveFromTarget) = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 7: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        (*(Vec3WA *)&g_Camera->moveToEye) = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 8: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        (*(Vec3WA *)&g_Camera->moveToTarget) = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 9:
        g_Camera->moveFrames = script->pc[1];
        g_Camera->flags |= 0x20;
        script->pc += 2;
        break;
    case 10: {
        int v;
        if (script->pc[1] == 0)
            v = 0;
        else if (script->pc[1] == 1)
            v = 1;
        else
            v = 2;
        g_Camera->moveEase = v;
        g_Camera->flags |= 0x20;
        script->pc += 2;
        break;
    }
    case 11:
        if (!GameCamera_IsMoveDone(g_Camera))
            return 0;
        script->pc += 1;
        break;
    case 12:
        GameCamera_ClearMove(g_Camera);
        script->pc += 1;
        break;
    case 13: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        GameCamera_SetMode(g_Camera, *a, 0);
        break;
    }
    case 14: {
        int *a;
        int *b;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        g_Camera->actorKind = *b;
        g_Camera->flags |= 0x20;
        break;
    }
    case 15: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        (*(Vec3WA *)&g_Camera->eyeOffset) = v;
        g_Camera->flags |= 0x20;
        script->pc += 4;
        break;
    }
    case 16:
        GameCamera_SetMode(g_Camera, g_Camera->prevMode, 0);
        script->pc += 1;
        break;
    case 17: {
        int *a;
        int r;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        r = GameCamera_TestModel((char *)g_Camera, (void *)(*a));
        script->res = r;
        script->res2 = r;
        break;
    }
    case 18:
        GameCamera_FaceTarget(g_Camera);
        script->pc += 1;
        break;
    case 19: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        g_Camera->pathEyeBase = v;
        script->pc += 4;
        break;
    }
    case 20: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        g_Camera->pathTargetOffset = v;
        script->pc += 4;
        break;
    }
    case 21: {
        float x = ((float *)script->pc)[1];
        float y = ((float *)script->pc)[2];
        g_Camera->yawMin = x;
        g_Camera->yawMax = y;
    }
        g_Camera->flags |= 0x20;
        script->pc += 3;
        break;
    case 22:
        GameCamera_StartShake(
            g_Camera, script->pc[1], script->pc[2], ((float *)script->pc)[3], ((float *)script->pc)[4]);
        script->pc += 5;
        break;
    case 23:
        if (GameCamera_IsShaking(g_Camera))
            return 0;
        script->pc += 1;
        break;
    case 24:
        t.x = g_Camera->eye.x;
        t.y = g_Camera->eye.y;
        t.z = g_Camera->eye.z;
        (*(Vec3WA *)&g_Camera->moveFromEye) = t;
        g_Camera->flags |= 0x20;
        t.x = g_Camera->target.x;
        t.y = g_Camera->target.y;
        t.z = g_Camera->target.z;
        (*(Vec3WA *)&g_Camera->moveFromTarget) = t;
        g_Camera->flags |= 0x20;
        script->pc += 1;
        break;
    case 25: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        g_Camera->pathId = *a;
        break;
    }
    case 26:
        GameCamera_StartOrbit(g_Camera, script->pc[1], ((float *)script->pc)[2], script->pc[3],
            ((float *)script->pc)[4], script->pc[5], ((float *)script->pc)[6]);
        script->pc += 7;
        break;
    case 27: {
        int n1 = script->pc[1];
        float a = ((float *)script->pc)[2];
        int n2 = script->pc[3];
        float b = ((float *)script->pc)[4];
        int n3 = script->pc[5];
        float c = ((float *)script->pc)[6];
        float r1, r2;
        float r3 = 0.0f;
        if (n1 > 0)
            r1 = a / (float)n1;
        else
            r1 = 0.0f;
        if (n2 > 0)
            r2 = b / (float)n2;
        else
            r2 = 0.0f;
        if (n3 > 0)
            r3 = c / (float)n3;
        else
            r3 = 0.0f;
        GameCamera_StartOrbit(g_Camera, n1, r1, n2, r2, n3, r3);
        script->pc += 7;
        break;
    }
    case 28:
        if (GameCamera_IsOrbiting(g_Camera))
            return 0;
        script->pc += 1;
        break;
    case 29:
        GameCamera_SetRoll(g_Camera, ((float *)script->pc)[1]);
        g_Camera->flags |= 0x20;
        script->pc += 2;
        break;
    case 30: {
        float a = ((float *)script->pc)[1];
        GameCamera_StartRollStep(g_Camera, script->pc[2], a);
    }
        script->pc += 3;
        break;
    case 31: {
        float a = ((float *)script->pc)[1];
        GameCamera_StartFovStep(g_Camera, script->pc[2], a);
    }
        script->pc += 3;
        break;
    case 32: {
        int *a;
        int v;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        v = *a;
        if (v == 13 || v == 1) {
            g_Camera->flags |= 0x10;
            g_Camera->approachFrames = 5;
        }
        g_Camera->prevMode = g_Camera->mode;
        g_Camera->mode = v;
        GameCamera_HaltShake(g_Camera);
        break;
    }
    case 33:
        ((GameCameraView *)g_Camera)->Set560(script->pc[1] != 0);
        script->pc += 1;
        break;
    case 34: {
        if (!Check())
            return 0;
        script->pc += 1;
        break;
    }
    case 35: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        g_Camera->flags |= *a;
        break;
    }
    case 36:
        GameCamera_StartShakeEx(g_Camera, 4, script->pc[1], ((float *)script->pc)[2], ((float *)script->pc)[3],
            ((float *)script->pc)[4], ((float *)script->pc)[5], ((float *)script->pc)[6], ((float *)script->pc)[7]);
        script->pc += 8;
        break;
    case 37: {
        Actor *act = Actor_FindByName((char *)(script->pc + 1));
        {
            int *p = script->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            script->pc = AFTER_STRING(p, n, 1);
        }
        if (act) {
            Vec3WA v;
            MatrixRows m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById(&act->model, 2, &m);
            v.x = m.position.x + sinf(ang) * ((float *)script->pc)[0];
            v.y = m.position.y + ((float *)script->pc)[1];
            v.z = m.position.z + cosf(ang) * ((float *)script->pc)[0];
            g_Camera->eye = v;
            g_Camera->flags |= 0x20;
        }
        script->pc += 2;
        break;
    }
    case 38: {
        Actor *act = Actor_FindByName((char *)(script->pc + 1));
        {
            int *p = script->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            script->pc = AFTER_STRING(p, n, 1);
        }
        if (act) {
            Vec3WA v;
            MatrixRows m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById(&act->model, 2, &m);
            v.x = m.position.x + sinf(ang) * ((float *)script->pc)[0];
            v.y = m.position.y + ((float *)script->pc)[1];
            v.z = m.position.z + cosf(ang) * ((float *)script->pc)[0];
            g_Camera->target = v;
            g_Camera->flags |= 0x20;
        }
        script->pc += 2;
        break;
    }
    case 39: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1] * 0.017453292f;
        v.y = ((float *)script->pc)[2] * 0.017453292f;
        v.z = ((float *)script->pc)[3] * 0.017453292f;
        g_Camera->angles = v;
        script->pc += 4;
        break;
    }
    case 40: {
        int *a;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        g_Camera->smoothFrame = *a;
        break;
    }
    case 41: {
        int *a;
        FieldObj *fieldObj;
        int *p;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        fieldObj = FieldObj_FindByName((const char *)(script->pc + 2), *a);
        if (fieldObj) {
            float ang = fieldObj->rotation.y;
            Vec3WA v;
            v.x = fieldObj->position.x + sinf(ang) * ((float *)script->pc)[0];
            v.y = fieldObj->position.y + ((float *)script->pc)[1];
            v.z = fieldObj->position.z + cosf(ang) * ((float *)script->pc)[0];
            (*(Vec3WA *)&g_Camera->moveToEye) = v;
            g_Camera->flags |= 0x20;
        }
        p = script->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            script->pc = AFTER_STRING(p, n, 2);
        }
        break;
    }
    case 42: {
        int *a;
        FieldObj *fieldObj;
        int *p;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        fieldObj = FieldObj_FindByName((const char *)(script->pc + 2), *a);
        if (fieldObj) {
            float ang = fieldObj->rotation.y;
            Vec3WA v;
            v.x = fieldObj->position.x + sinf(ang) * ((float *)script->pc)[0];
            v.y = fieldObj->position.y + ((float *)script->pc)[1];
            v.z = fieldObj->position.z + cosf(ang) * ((float *)script->pc)[0];
            (*(Vec3WA *)&g_Camera->moveToTarget) = v;
            g_Camera->flags |= 0x20;
        }
        p = script->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            script->pc = AFTER_STRING(p, n, 2);
        }
        break;
    }
    case 43:
        if (g_Camera)
            GameCamera_HaltShake(g_Camera);
        script->pc += 1;
        break;
    case 44: {
        float a = ((float *)script->pc)[1];
        if (g_Camera)
            GameCamera_SetNear(g_Camera, a);
    }
        script->pc += 2;
        break;
    case 45: {
        float a = ((float *)script->pc)[1];
        if (g_Camera)
            GameCamera_SetFar(g_Camera, a);
    }
        script->pc += 2;
        break;
    case 46:
        if (g_Camera)
            GameCamera_SetNear(g_Camera, 0.4f);
        script->pc += 1;
        break;
    case 47:
        if (g_Camera)
            GameCamera_SetFar(g_Camera, 10000.0f);
        script->pc += 1;
        break;
    case 48: {
        float x = ((float *)script->pc)[1];
        float y = ((float *)script->pc)[2];
        float z = ((float *)script->pc)[3];
        Actor *act = Actor_FindByName((const char *)(script->pc + 4));
        if (act) {
            Vec3WA v;
            v.x = ((float *)Actor_BackupPos(act))[0] + x;
            v.y = ((float *)Actor_BackupPos(act))[1] + y;
            v.z = ((float *)Actor_BackupPos(act))[2] + z;
            GameCamera_SetMode(g_Camera, 5, 0);
            g_Camera->eye = v;
        }
        {
            int *p = script->pc;
            int n;
            script->pc = p + 4;
            n = strlen(script->str) + 1;
            script->pc = p + 4 + STRING_WORDS(n);
        }
        break;
    }
    case 49: {
        float x = ((float *)script->pc)[1];
        float y = ((float *)script->pc)[2];
        float z = ((float *)script->pc)[3];
        Actor *act = Actor_FindByName((const char *)(script->pc + 4));
        if (act) {
            Vec3WA v;
            v.x = ((float *)Actor_BackupPos(act))[0] + x;
            v.y = ((float *)Actor_BackupPos(act))[1] + y;
            v.z = ((float *)Actor_BackupPos(act))[2] + z;
            g_Camera->target = v;
        }
        {
            int *p = script->pc;
            int n;
            script->pc = p + 4;
            n = strlen(script->str) + 1;
            script->pc = p + 4 + STRING_WORDS(n);
        }
        break;
    }
    case 50:
        GameCamera_SetFovNow((int)g_Camera, ((float *)script->pc)[1] * 0.017453292f);
        script->pc += 2;
        break;
    case 51:
        GameCamera_SetRollNow((int)g_Camera, ((float *)script->pc)[1]);
        script->pc += 2;
        break;
    case 52: {
        Camera *camera;
        GameCamera_ApplyToCamera(g_Camera);
        GameCamera_BuildView(g_Camera);
        GameCamera_BuildProjection(g_Camera);
        GameCamera_ApplyView(g_Camera);
        GameCamera_ApplyProjection(g_Camera);
        g_Camera->flags |= 0x20;
        camera = &g_Camera->camera;
        if (camera) {
            camera->dirty |= 1;
            camera->dirty |= 2;
        }
        script->pc += 1;
        break;
    }
    case 53:
        g_Camera->flags |= 0x80;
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

#define SKIPAT(o)                                                                                                      \
    do {                                                                                                               \
        int *p_ = script->pc;                                                                                          \
        int n_ = strlen((const char *)(p_ + (o))) + 1;                                                                 \
        script->pc = AFTER_STRING(p_, n_, o);                                                                          \
    } while (0)

int *ScriptOp_FieldScene(Script *script)
{
    int *a;
    int *b;
    int *c;
    int result;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (!(g_GameState.flags & 0x280000))
            Field_SetArea(*a);
        break;
    case 1:
        Field_Destroy();
        script->pc += 1;
        break;
    case 2:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Field_RequestArea(*a, *b);
        break;
    case 3: {
        int off = script->pc[1];
        FieldTrigger_SetLeaveScript((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 4: {
        int off = script->pc[1];
        FieldTrigger_SetZoneLeaveScript((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 5: {
        int *p;
        int n;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        p = script->pc;
        n = strlen(script->str) + 1;
        script->pc = p + STRING_WORDS(n);
    } break;
    case 6:
        script->res2 = Field_IsActive() ? (script->res = FieldTrigger_GetCurrentId()) : (script->res = -1);
        script->pc += 1;
        break;
    case 7:
        if (Field_IsActive())
            AreaShape_LinkObjects();
        script->pc += 1;
        break;
    case 8: {
        Vec3A v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        BgField_UpdateCurrentVisibility((&v));
        script->pc += 4;
        break;
    }
    case 9:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Field_SetEnabled((unsigned char)(*a != 0), 1);
        break;
    case 10:
        Field_CopyScript(script);
        script->pc += 1;
        break;
    case 11: {
        int off = script->pc[1];
        Field_SetPointTable((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (Field_IsActive())
            FieldTrigger_SetScriptValue(*a);
        break;
    case 13:
        script->res2 = Field_IsActive() ? (script->res = FieldTrigger_GetScriptValue()) : (script->res = 0);
        script->pc += 1;
        break;
    case 14: {
        int off = script->pc[1];
        Field_SetPointNames((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 15:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BgField_SetCurrentShapeVisible(*a, (int)script->pc, (unsigned char)(*b != 0));
        SKIPAT(0);
        break;
    case 16:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (Field_IsActive())
            BgField_SetCurrentModelFlags(*a, *b);
        break;
    case 17:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 18:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 19: {
        void *p1, *p2;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        p1 = DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), *a);
        p2 = DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), *b);
        if (p1 && p2) {
            result = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), p1, p2);
            script->res = result;
            script->res2 = result;
        }
        break;
    }
    case 20: {
        int off = script->pc[1];
        BgField_SetLightBox((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 21:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = BgField_GetCurrentModel(*a);
        script->res = result;
        script->res2 = result;
        break;
    case 22: {
        int k = script->pc[1];
        int x = script->pc[2];
        float w = ((float *)script->pc)[3];
        int y = script->pc[4];
        int z = script->pc[5];
        script->pc += 6;
        Battle_StartFromField(Actor_FindByKind(0), Actor_FindByKind(k), x, 1, y, z, w);
        return 0;
    }
    case 25: {
        Actor *actor;
        Vec3A pos;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        actor = Actor_FindByKind(*a);
        if (actor) {
            Actor_GetPos(actor, &pos);
            BgField_UpdateCurrentVisibility((&pos));
        }
        break;
    }
    case 26:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldAsset_CreateProps(*a);
        break;
    case 27:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        FieldAsset_LoadProp((int)script->pc, *a, *b, *c);
        SKIPAT(0);
        break;
    case 28: {
        FieldScene *scene;
        script->res = 0;
        script->res2 = 0;
        scene = (FieldScene *)Field_Get();
        if (scene) {
            BattleParam *battle = &scene->battle;
            if (battle) {
                switch (battle->outcome) {
                case 0:
                    script->res = 1;
                    script->res2 = 1;
                    break;
                case 1:
                    script->res = 0;
                    script->res2 = 0;
                    break;
                case 2:
                    script->res = -1;
                    script->res2 = -1;
                    break;
                }
            }
        }
        script->pc += 1;
        break;
    }
    case 29:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        ScriptOp_FieldSceneStub(script->pc, *a, *b);
        SKIPAT(0);
        break;
    case 30:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        FieldModel_PlayAnim((int *)(void *)FieldAsset_GetProp(*a), *b, *c);
        break;
    case 31: {
        BgLight *light = BgField_GetLight();
        if (light) {
            light->direction.x = ((float *)script->pc)[1];
            light->direction.y = ((float *)script->pc)[2];
            light->direction.z = ((float *)script->pc)[3];
        }
        script->pc += 4;
        break;
    }
    case 32: {
        BgLight *light = BgField_GetLight();
        if (light)
            light->shadowColor = script->pc[1];
        script->pc += 2;
        break;
    }
    case 33: {
        BgLight *light = BgField_GetLight();
        if (light)
            light->enabled = script->pc[1];
        script->pc += 2;
        break;
    }
    case 34: {
        BgLight *light = BgField_GetLight();
        if (light) {
            light->position.x = ((float *)script->pc)[1];
            light->position.y = ((float *)script->pc)[2];
            light->position.z = ((float *)script->pc)[3];
        }
        script->pc += 4;
        break;
    }
    case 35: {
        BgFieldModel *model;
        int i;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        model = (BgFieldModel *)BgField_GetModels();
        if (model) {
            for (i = 0; i < 2; i++) {
                if (model[i].flags & 1)
                    SetMotionPaused(&model[i].model, *a != 0);
            }
        }
        break;
    }
    case 36: {
        BgFieldModel *model;
        int i;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        model = (BgFieldModel *)BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (model[i].flags & 1)
                SetUvPaused(&model[i].model, *a != 0);
        }
        break;
    }
    case 37: {
        BgFieldModel *model;
        int i;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        model = (BgFieldModel *)BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (model[i].flags & 1)
                SetColorPaused(&model[i].model, *a != 0);
        }
        break;
    }
    case 38: {
        BgFieldModel *model;
        int i;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        model = (BgFieldModel *)BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (model[i].flags & 1)
                SetMaterialPaused(&model[i].model, *a != 0);
        }
        break;
    }
    case 39: {
        void *l;
        DesignMarker *marker, *src;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        l = (void *)BgField_GetDesign();
        marker = DesignData_FindMarkerByData((DesignData *)l, *a);
        if (marker && (src = DesignData_FindStartMarker((DesignData *)l, *b)) != 0) {
            AreaShape *areaShape;
            marker->position = src->position;
            areaShape = AreaShape_FindByShape(marker);
            if (areaShape)
                areaShape->owner = 0;
        }
        break;
    }
    case 40:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 41:
        Field_ChangeArea(g_GameState.nextArea);
        script->pc += 1;
        break;
    case 42:
        Field_Unload();
        script->pc += 1;
        break;
    case 43:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        break;
    case 44:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Treasure_Open((int)script, *a);
        script->res = result;
        script->res2 = result;
        break;
    case 45: {
        int x = script->pc[1];
        float w = ((float *)script->pc)[2];
        int y = script->pc[3];
        int z = script->pc[4];
        int *name = script->pc + 5;
        Actor *p0;
        script->pc = name;
        p0 = Actor_FindByKind(0);
        Battle_StartFromField(p0, Actor_FindByName((const char *)name), x, 1, y, z, w);
        {
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = p + STRING_WORDS(n);
        }
        return 0;
    }
    case 46: {
        int i;
        if (BgField_GetMap()) {
            int n = DesignData_GetModelCount((DesignData *)(((DungeonMap *)BgField_GetMap())->design));
            FieldModel **models = (FieldModel **)((DungeonMap *)BgField_GetMap())->models;
            int j;
            for (j = 0; j < n; j++) {
                if (models[j] && ((int)models[j]->models) &&
                    strcmp(models[j]->name, (const char *)(script->pc + 7)) == 0) {
                    int *p = script->pc;
                    FieldModel_SetPaletteAnim(models[j], p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                    break;
                }
            }
        }
        for (i = 0; i < FieldAsset_GetPropCount(); i++) {
            char *e = (char *)FieldAsset_GetProp(i);
            if (e && strcmp(e + 4, (const char *)(script->pc + 7)) == 0) {
                int *p = script->pc;
                FieldAsset_SetPropColor(i, p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                break;
            }
        }
        {
            int len;
            script->pc = AFTER_STRING(script->pc, len = strlen(script->str + 0x1C) + 1, 7);
        }
        break;
    }
    case 47: {
        int i;
        for (i = 0; i < FieldAsset_GetPropCount(); i++) {
            char *e = (char *)FieldAsset_GetProp(i);
            if (e && strcmp(e + 4, (const char *)(script->pc + 2)) == 0)
                FieldAsset_SetPropLoop(i, script->pc[1]);
        }
        SKIPAT(2);
        break;
    }
    case 48: {
        int off = script->pc[1];
        ScreenFilter_Set((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 49: {
        Actor *actor = Actor_FindByKind(0);
        script->res = 0;
        script->res2 = 0;
        if (actor && g_GameState.pauseMode == 0 && (actor->action == ACTION_WALK || actor->action == ACTION_RUN)) {
            script->res = 1;
            script->res2 = 1;
        }
        script->pc += 1;
        break;
    }
    case 50:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 51:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 52: {
        int *p = Script_ReadOpOperand(script, script->pc, &a);
        script->pc = p;
        BgField_StartCurrentPaletteAnim(*a, (int)(p + 5), p[0], p[1], p[2], p[3], ((float *)p)[4]);
        SKIPAT(5);
        break;
    }
    case 54: {
        float *fx, *fy;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, (int **)&fx);
        script->pc = Script_ReadOperand(script, script->pc, (int **)&fy);
        script->pc = Script_ReadOperand(script, script->pc, &b);
        {
            int i = *a;
            float x = *fx;
            float y = *fy;
            BgField_StartCurrentModelFade(i, *b, x, y);
        }
        break;
    }
    case 55:
        script->pc += 1;
        break;
    case 56:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        break;
    case 57:
        script->pc += 2;
        break;
    case 58: {
        int *p;
        int n;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (ObjFile_FindDataByName((const char *)script->pc, 0, 0) || (g_GameState.flags & GAME_DUNGEON))
            TexBank_Load((char *)script->pc, *a, 0);
        p = script->pc;
        n = strlen(script->str) + 1;
        script->pc = p + STRING_WORDS(n);
    } break;
    case 59: {
        int *p = script->pc;
        int n = strlen(script->str + 4) + 1;
        script->pc = AFTER_STRING(p, n, 1);
        break;
    }
    case 60:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Field_LoadTexture(*a, (int)script->pc);
        script->res = result;
        script->res2 = result;
        SKIPAT(0);
        break;
    case 61:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 62:
        script->pc += 1;
        break;
    case 63: {
        int *p = script->pc;
        int n = strlen(script->str + 4) + 1;
        script->pc = AFTER_STRING(p, n, 1);
        break;
    }
    case 64:
        script->pc += 1;
        break;
    case 65:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        result = Treasure_OpenByGroup(script, *a);
        script->res = result;
        script->res2 = result;
        break;
    case 80: {
        int off = script->pc[1];
        Dialog_Open((int)(script->base + off), 1, 2);
    }
        script->pc += 2;
        break;
    case 81:
        if (!Dialog_StopScript()) {
            g_GameState.flags &= ~GAME_SCREEN_OPEN;
            script->pc += 1;
        }
        return 0;
    case 82:
        result = Dialog_GetYesNoResult();
        script->res = result;
        script->res2 = result;
        script->pc += 1;
        break;
    case 83: {
        int off = script->pc[1];
        Dialog_OpenMode3((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 84: {
        int off = script->pc[1];
        Field_SetScriptTable((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 85:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 86:
        Save_FillMasterMp();
        Save_FillServantHpMp();
        script->pc += 1;
        break;
    case 87: {
        Actor *a1, *a2;
        int v;
        int *name = script->pc + 1;
        a1 = Actor_FindByName((const char *)name);
        {
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = AFTER_STRING(p, n, 1);
        }
        name = script->pc;
        a2 = Actor_FindByName((const char *)name);
        {
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = p + STRING_WORDS(n);
        }
        v = script->pc[1];
        script->pc += 1;
        Battle_StartFromField(a1, a2, 0, 1, 3, v, 0.0f);
        return 0;
    }
    case 88:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->res2 = Treasure_GiveItem(*a, *b, *c);
        break;
    case 89:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        {
            int off = *a;
            Dialog_OpenItem((int)(script->base + off), 1, 2);
        }
        break;
    case 90:
        FieldStatus_Add(-1, 0x70, 0, 0);
        FieldStatus_Remove(0x6E);
        script->pc += 1;
        break;
    case 91: {
        Actor *actor = Actor_FindByKind(Field_GetEnemyKind());
        script->res = 0;
        script->res2 = 0;
        if (actor) {
            if (strcmp(actor->name, (const char *)(script->pc + 1)) == 0) {
                script->res = 1;
                script->res2 = 1;
            }
        }
        int n;
        script->pc = AFTER_STRING(script->pc, n = strlen(script->str + 4) + 1, 1);
        break;
    }
    case 92:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc += 1;
        break;
    case 93:
        Field_Exit();
        break;
    case 94: {
        int off = script->pc[1];
        Dialog_OpenMode5((int)(script->base + off), 0);
    }
        script->pc += 2;
        break;
    case 95: {
        int o1 = script->pc[1];
        Dialog_OpenMode5((int)(script->base + o1), (int)(script->base + script->pc[2]));
    }
        script->pc += 3;
        break;
    case 96: {
        int off = script->pc[1];
        Dialog_OpenMode1((int)(script->base + off), 1);
    }
        script->pc += 2;
        break;
    case 97: {
        int o1 = script->pc[1];
        Dialog_OpenMode2((int)(script->base + o1), (int)(script->base + script->pc[2]), 1);
    }
        script->pc += 3;
        break;
    case 98: {
        int off = script->pc[1];
        Dialog_OpenMode4((int)(script->base + off));
    }
        script->pc += 2;
        break;
    case 99: {
        int off = script->pc[1];
        Dialog_OpenMode6((int)(script->base + off), 0);
    }
        script->pc += 2;
        break;
    case 100: {
        int o1 = script->pc[1];
        Dialog_OpenMode6((int)(script->base + o1), (int)(script->base + script->pc[2]));
    }
        script->pc += 3;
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

#define PL (((Actor *)g_ScriptContext.actor))

inline int PickId(int k)
{
    int id = 0x11F4004;
    if (k == 0x61 || k == 0x70)
        id = 0x11F4005;
    return id;
}

inline void SetMotionPaused(Actor *actor, bool paused)
{
    actor->model.motionPaused = paused;
}

inline void GetNodeR(Actor *actor, int k, Vec3WA &o, float a, float b, float c)
{
    Actor_ResolvePosition(actor, k, &o, a, b, c);
}

inline float Arg(Script *script, int k)
{
    return ((float *)script->pc)[k];
}

int *ScriptOp_Proc(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    float *speedPtr;
    int result;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        Chara_InitCommon();
        script->pc += 1;
        break;
    case 1:
        Proc_UpdateInput();
        script->pc += 1;
        break;
    case 2:
        Proc_UpdateAnimations();
        script->pc += 1;
        break;
    case 3:
        Proc_UpdatePositions();
        script->pc += 1;
        break;
    case 4:
        Proc_UpdateCollisions();
        script->pc += 1;
        break;
    case 5:
        Proc_Render3D();
        script->pc += 1;
        break;
    case 6:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        Chara_LoadModel((int)((void *)*a), (int)((void *)*b), *c, -1, -1, 1, 0, 1, 0, -1, 1, 0, 0, 0, 0);
        break;
    case 7:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL)
            Chara_SetHp(PL, *a);
        break;
    case 8:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL)
            Chara_SetMp(PL, *a);
        break;
    case 9:
        script->res2 = PL ? (script->res = Chara_GetHp(PL)) : (script->res = 0);
        script->pc += 1;
        break;
    case 10:
        script->res2 = PL ? (script->res = Chara_GetMp(PL)) : (script->res = 0);
        script->pc += 1;
        break;
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL) {
            PL->action = *a;
            PL->currentAction = ACTION_NONE;
            PL->flags |= 0x100000;
        }
        return 0;
    case 12:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL) {
            PL->primaryAction = *a;
            PL->flags |= 2;
        }
        break;
    case 13:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL) {
            PL->secondaryAction = *a;
            PL->flags |= 0x200;
        }
        break;
    case 14:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->leader) {
            result = PL->leader->options & *a;
            script->res = result;
            script->res2 = result;
        }
        break;
    case 15:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->partner) {
            result = PL->partner->options & *a;
            script->res = result;
            script->res2 = result;
        }
        break;
    case 16:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL) {
            PL->serial = GameState_NextSerial();
            PL->f80 = *a;
        }
        break;
    case 17:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        if (PL)
            Actor_StartOverlay(PL, *c, *a, -1, *b);
        break;
    case 18: {
        if (PL)
            Actor_SetSpeedFixed(PL, Actor_GetFieldSpeed(PL));
        script->pc += 1;
        break;
    }
    case 19:
        script->res2 =
            PL ? (script->res = Item_GetScriptIndex(PL->usedItemCategory, PL->usedItemId)) : (script->res = 0);
        script->pc += 1;
        break;
    case 20:
        if (PL)
            Actor_Reappear(PL);
        script->pc += 1;
        break;
    case 21:
        if (PL) {
            PL->stateFlags |= 0x10000;
            Actor_StartFade(PL, 1, 0xFFFFFF, 0x10);
            PL->reappearDelay = 0x96;
        }
        script->pc += 1;
        break;
    case 22:
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->safeTime) {
            script->res = 1;
            script->res2 = 1;
        }
        script->pc += 1;
        break;
    case 23:
        script->res = 0;
        script->res2 = 0;
        if (PL) {
            result = EnemyId_GetRank(PL->charaId, PL->id);
            script->res = result;
            script->res2 = result;
        }
        script->pc += 1;
        break;
    case 24:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        if (PL && PL->partner)
            Actor_StartOverlay(PL->partner, *c, *a, -1, *b);
        break;
    case 25:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL)
            Actor_PlayActionSe(PL, *a);
        break;
    case 26:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        if (PL)
            Actor_StartTint(PL, *a, *b, *c, *d);
        break;
    case 27:
        if (PL)
            Player_UseItem(PL->usedItemCategory, PL->usedItemId);
        script->pc += 1;
        break;
    case 28:
        if (PL)
            Player_UseSkill((void *)PL->usedSkill, PL->skillCost);
        script->pc += 1;
        break;
    case 29:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->leader) {
            result = PL->leader->stateFlags & *a;
            script->res = result;
            script->res2 = result;
        }
        break;
    case 50:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL) {
            Actor_PlayMotion(PL, *a, *b, 0.0f);
            PL->motionSet->flags |= 4;
        }
        break;
    case 51:
        if (!PL)
            return 0;
        if (!(PL->motionSet->flags & 2))
            return 0;
        script->pc += 1;
        break;
    case 52:
        script->res2 = PL ? (script->res = PL->motionSet->flags & 2) : (script->res = 0);
        script->pc += 1;
        break;
    case 53: {
        Actor *actor;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL && (actor = Actor_FindByLeader(PL)) != 0) {
            actor->secondaryAction = *a;
            actor->flags |= 0x200;
        }
        break;
    }
    case 54:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, (int **)&speedPtr);
        script->res = 0;
        script->res2 = 0;
        if (PL) {
            switch (*a) {
            case 0: {
                float f = Actor_GetStickTurn(PL, 0) * 57.29578f;
                Actor *actor = PL;
                Actor_TurnToDeg(actor, f + Actor_GetYaw((Actor *)actor) * 57.29578f, *speedPtr);
                script->res = 1;
                script->res2 = 1;
            } break;
            case 1: {
                if (PL->nearestTarget) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(PL->nearestTarget, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float yaw = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, yaw);
                    script->res = 1;
                    script->res2 = 1;
                }
            } break;
            case 2: {
                if (PL->targetActor) {
                    Vec3WA q;
                    Actor_GetPos(PL->targetActor, &q);
                    Actor_TurnTowardPosition(PL, &q, *speedPtr);
                    script->res = 1;
                    script->res2 = 1;
                }
            } break;
            case 3: {
                Actor *actor = PL->leader;
                if (actor && actor->nearestTarget) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(actor->nearestTarget, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float yaw = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, yaw);
                    script->res = 1;
                    script->res2 = 1;
                }
            } break;
            case 4: {
                if (PL->leader) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(PL->leader, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float yaw = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, yaw);
                    script->res = 1;
                    script->res2 = 1;
                }
            } break;
            case 5: {
                if (PL->partner) {
                    Vec3WA q;
                    Actor_GetPos(PL->partner, &q);
                    Actor_TurnTowardPosition(PL, &q, *speedPtr);
                    script->res = 1;
                    script->res2 = 1;
                }
            } break;
            }
        }
        break;
    case 55:
        if (PL) {
            if (!Actor_IsMoveDone(PL))
                return 0;
        }
        script->pc += 1;
        break;
    case 56:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL)
            Actor_SetHands(PL, *a, *b, 0);
        break;
    case 57: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        float *floatArgs = (float *)script->pc;
        if (PL) {
            Vec3WA o;
            Actor_ResolvePosition(PL, *a, &o, floatArgs[0], floatArgs[1], floatArgs[2]);
            Actor_SetPosVec(PL, &o);
            floatArgs = (float *)script->pc;
        }
        script->pc = (int *)(floatArgs + 3);
        break;
    }
    case 58: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        float *floatArgs = (float *)script->pc;
        if (PL) {
            float yaw = Actor_ResolveTurnAngle(PL, *a, *floatArgs * 0.017453292f);
            Actor_SetRotY(PL, yaw);
            floatArgs = (float *)script->pc;
        }
        script->pc = (int *)(floatArgs + 1);
        break;
    }
    case 59:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL) {
            if (PL->motionMode == -1)
                Actor_PlayMotion(PL, *a, *b, 0.0f);
            else
                Actor_PlayMotion(PL, *a, PL->motionMode, 0.0f);
        }
        break;
    case 60:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        break;
    case 61:
        script->res2 = PL ? (script->res = PL->buttons[0]) : (script->res = 0);
        script->pc += 1;
        break;
    case 62:
        script->res2 = PL ? (script->res = PL->buttons[2]) : (script->res = 0);
        script->pc += 1;
        break;
    case 63:
        script->res2 = PL ? (script->res = PL->buttons[3]) : (script->res = 0);
        script->pc += 1;
        break;
    case 64:
        script->res2 = PL ? (script->res = PL->buttons[1]) : (script->res = 0);
        script->pc += 1;
        break;
    case 65:
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->leader) {
            result = PL->leader->buttons[0];
            script->res = result;
            script->res2 = result;
        }
        script->pc += 1;
        break;
    case 66:
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->leader) {
            result = PL->leader->buttons[2];
            script->res = result;
            script->res2 = result;
        }
        script->pc += 1;
        break;
    case 67:
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->leader) {
            result = PL->leader->buttons[3];
            script->res = result;
            script->res2 = result;
        }
        script->pc += 1;
        break;
    case 68:
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->leader)
            script->res2 = script->res = PL->leader->buttons[1];
        script->pc += 1;
        break;
    case 69:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        {
            Actor *actor = PL;
            Model *model = &actor->model;
            if (actor) {
                float f = model->frame;
                Actor_PlayMotion(actor, *a, *b, f);
            }
        }
        break;
    case 70:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL)
            Actor_ShowWeapon(PL, *a, *b);
        break;
    case 71: {
        if (PL)
            Actor_PlayMotion(PL, -1, SkillData_Get18(PL->usedSkill), 0.0f);
        script->pc += 1;
        break;
    }
    case 72:
        script->res2 = PL ? (script->res = PL->usedSkill) : (script->res = 0);
        script->pc += 1;
        break;
    case 73:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL)
            ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 74:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL)
            PL->firstLock = *a;
        break;
    case 75:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL)
            ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 76:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL)
            PL->secondLock = *a;
        break;
    case 77:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (PL) {
            if (*a)
                PL->motionSet->flags |= 4;
            else
                PL->motionSet->flags &= ~4;
        }
        break;
    case 96:
        if (PL) {
            if (PL->partner) {
                Vec3WA pa;
                Vec3WA pb;
                Vec3WA floatArgs;
                Vec3WA pe;
                Actor_GetPos(PL, &pa);
                GetNodeR(PL->partner, 3, pb, Arg(script, 1), 0.0f, 0.0f);
                pa.y += 0.5f;
                pb.y += 0.5f;
                result = CollisionGroup_RayCast(
                    (CollisionGroup *)BgField_GetCollisionList(), &pa, &pb, 2, (Vec4A *)&pe, &floatArgs, 0);
                script->res = result;
                script->res2 = result;
            } else {
                script->res = 0;
                script->res2 = 0;
            }
        }
        script->pc += 2;
        break;
    case 100:
        result = 0;
        if (PL) {
            result = script->res = Actor_StartAutoBattle(PL);
        }
        script->res2 = result;
        script->pc += 1;
        break;
    case 101:
        if (PL) {
            FieldObj *fieldObj = FieldObj_FindNearest(&PL->position, 0x1000, 0x10020, 0);
            if (fieldObj) {
                result = AreaShape_RemoveGroup((*(void **)&fieldObj->id), 1);
                script->res = result;
                script->res2 = result;
                if (result) {
                    PL->treasureCount++;
                    PL->aiEvents |= 8;
                }
            }
        }
        script->pc += 1;
        break;
    case 102:
        if (PL) {
            Actor_RunAiScript(PL, (int *)PL->floorScript, 0);
            Actor_TickCooldown(PL);
        }
        script->pc += 1;
        break;
    case 103:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (PL) {
            Actor *actor;
            int k;
            int id;
            if (*a) {
                if (!PL->partner)
                    break;
                k = *b;
                actor = PL->partner;
            } else {
                k = *b;
                actor = PL;
            }
            id = 0;
            switch (k) {
            case 0:
                id = actor->fieldEffectId;
                break;
            case 1:
                id = actor->fieldEffectGroup;
                break;
            }
            if (id != -1) {
                Vec3WA v = actor->position;
                v.y += 0.35f;
                DungeonDamage_Show(&v, id, -1, 0, *b);
            }
        }
        break;
    case 104: {
        script->res = 0;
        script->res2 = 0;
        if (PL && PL->nearestTarget) {
            if (Actor_CompareLevel(PL, PL->nearestTarget) == 2) {
                script->res = 1;
                script->res2 = 1;
            }
        }
        script->pc += 1;
        break;
    }
    case 105: {
        int v = script->pc[1];
        if (PL)
            SetMotionPaused(PL, v != 0);
    }
        script->pc += 2;
        break;
    case 106:
        if (PL) {
            Actor *actor = PL;
            if (actor->fx == 0) {
                int id = -1;
                id = PickId(CharaId_GetBase(actor->id));
                if (id != -1)
                    actor->fx = FieldEffect_Attach(actor, id, 0x385, 3, -1.0f);
            }
        }
        script->pc += 1;
        break;
    case 107:
        if (PL)
            PL->speedScale = PL->baseSpeedScale;
        script->pc += 1;
        break;
    case 108:
        if (PL)
            PL->speedScale = 1.0f;
        script->pc += 1;
        break;
    case 109:
        Chara_SetTaskEnabled(script->pc[1] != 0);
        script->pc += 2;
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
                sprintf(path, D_08A1F270, Chara_GetSlot(actor->id), actor->variant);
            else
                sprintf(path, D_08A1F284, Chara_GetSlot(actor->id));
            CharaData_Find(actor->id);
            {
                int h = (int)MotionPak_Load(path, 0);
                MotionSet_SetPak(((MotionSet *)actor->motionSet), 5, h);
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
