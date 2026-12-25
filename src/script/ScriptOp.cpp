#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/battle_funcs.h"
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
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_status_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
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
#include "game/player_funcs.h"
#include "game/portrait_funcs.h"
#include "game/proc_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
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
void Pak_Request(int *path, int a, int b, int c, int d);
int Pak_PendingCount(void);
void Pak_Release(int *name);
extern int func_08806D18(void);
extern void Field_SetArea(int a);
extern void Field_Destroy(void);
extern void Field_RequestArea(int a, int b);
extern int Field_IsActive(void);
extern void BgField_UpdateCurrentVisibility(Vec3A *p);
extern void Field_SetEnabled(unsigned char a, int b);
extern void Field_CopyScript(Script *s);
extern void Field_SetPointTable(char *p);
extern void Field_SetPointNames(char *p);
extern void BgField_SetCurrentShapeVisible(int a, int *pc, unsigned char b);
extern void BgField_SetCurrentModelFlags(int a, int b);
extern void *BgField_GetDesign(void);
extern void *BgField_GetNavigation(void);
extern void BgField_SetLightBox(char *p);
extern int BgField_GetCurrentModel(int a);
extern void Field_ChangeArea(int a);
extern void Field_Unload(void);
extern void BgField_StartCurrentPaletteAnim(int a, int *name, int b, int c, int d, int e, float f);
extern void BgField_StartCurrentModelFade(int a, int b, float c, float d);
extern int Field_LoadTexture(int a, int *pc);
extern void Field_SetScriptTable(char *p);
extern int Field_GetEnemyKind(void);
extern void Field_Exit(void);
extern void *BgField_GetCollisionList(float f);
extern char D_08A1F270[1];
extern char D_08A1F284[1];
}

void ScriptOp_FieldObjStub(void *arg0)
{
}

int ScriptOp_RenderTaskStub2(void)
{
    return 1;
}

int ScriptOp_RenderTaskStub5(void)
{
    return 1;
}

int *ScriptOp_Vars(Script *s)
{
    int v = Script_Arg(s, s->pc[1]);
    int idx = Script_VarIndex(s, s->pc[2]);
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->owner->vars[idx] = v;
        break;
    case 1:
        s->owner->vars[idx] += v;
        break;
    case 2:
        s->owner->vars[idx] -= v;
        break;
    case 3:
        s->owner->vars[idx] *= v;
        break;
    case 4:
        s->owner->vars[idx] /= v;
        break;
    case 5:
        s->owner->vars[idx] %= v;
        break;
    }
    s->pc += 3;
    return s->pc;
}

int *ScriptOp_05(Script *s)
{
    int op = (s->pc[0] >> 8) & 0xFF;
    int *val = 0;
    int v;
    int idx;
    s->pc = Script_ReadOpOperand(s, s->pc, &val);
    v = *val;
    idx = s->pc[0];
    switch (op) {
    case 0:
        s->owner->vars[idx] = v;
        break;
    case 1:
        s->owner->vars[idx] += v;
        break;
    case 2:
        s->owner->vars[idx] -= v;
        break;
    case 3:
        s->owner->vars[idx] *= v;
        break;
    case 4:
        s->owner->vars[idx] /= v;
        break;
    case 5:
        s->owner->vars[idx] %= v;
        break;
    }
    s->pc += 2;
    return s->pc;
}

struct ScriptView : Script {
    ScriptView();
};

struct Task {
    char p[0x50];
    unsigned int scriptFlags;
    char p54[0xE0 - 0x54];
    char matrix[0x40];
    int layer;
    char p124[0x140 - 0x124];
    Task();
};

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

#define SKIP_STR(p)                                                                                                    \
    do {                                                                                                               \
        int *p_ = (p);                                                                                                 \
        int n_ = strlen((const char *)p_) + 1;                                                                         \
        (p) = p_ + ((n_ + 3) & ~3) / 4;                                                                                \
    } while (0)

int *ScriptOp_Control(ScriptView *s)
{
    int *a;
    int *b;
    int *c;
    int *pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = 0;
        break;
    case 1:
        s->owner->flags |= 1;
        s->pc = 0;
        break;
    case 2:
        if (s->wait == 0) {
            Script_ReadOpOperand(s, s->pc, &a);
            s->timer = 0;
            s->wait = *a << 8;
            return 0;
        }
        s->timer += s->owner->speed;
        if (s->timer < s->wait)
            return 0;
        s->timer = 0;
        s->wait = 0;
        s->pc = s->pc + 3;
        break;
    case 3:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->varCount = *a;
        s->owner->vars = (int *)Mem_NewArray(s->owner->varCount << 2);
        memset(s->vars, 0, s->owner->varCount << 2);
        break;
    case 4:
        if (s->owner->vars) {
            if (!(s->flags & 0x40))
                Mem_FreeHeap3(s->owner->vars);
            s->owner->varCount = 0;
        }
        s->pc = s->pc + 1;
        break;
    case 5: {
        Task *t = new Task;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int r = ScriptTask_LoadFile((ScriptTask *)t, (const char *)s->pc);
            s->res = r;
            s->res2 = r;
        }
        if (s->flags & 4) {
            t->scriptFlags |= 4;
            memcpy(t->matrix, s->mtx, 0x40);
            t->layer = s->layer;
        }
        SKIP_STR(s->pc);
        break;
    }
    case 6:
        if (s->timer == 0) {
            Script_ReadOpOperand(s, s->pc, &a);
            s->timer = *a;
            return 0;
        }
        if (--s->timer != 0)
            return 0;
        s->pc = s->pc + 3;
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->speed = *a;
        break;
    case 8: {
        int v = s->owner->speed;
        s->pc = s->pc + 1;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 9:
        Script_ReadOpOperand(s, s->pc, &a);
        if (ScriptTask_FindById(*a))
            return 0;
        s->pc += 3;
        break;
    case 10: {
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->subCount = *a;
        s->subs = (ScriptView *)__vec_new(0, s->subCount, sizeof(ScriptView), (void *)Script_Init);
        for (i = 0; i < s->subCount; i++) {
            s->subs[i].owner = s;
            s->subs[i].base = s->base;
        }
        break;
    }
    case 11:
        if (s->subs) {
            __vec_delete(s->subs, -1, sizeof(ScriptView), (void *)Script_Dtor, 1, 0);
            s->subs = 0;
            s->subCount = 0;
        }
        s->pc = s->pc + 1;
        break;
    case 12:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = pc;
        Script_PrepareSub(&s->owner->subs[*a], *pc);
        s->pc += 1;
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->subs[*a].pc = 0;
        s->owner->subs[*a].frameCode = 0;
        s->owner->subs[*a].drawCode = 0;
        break;
    case 14:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        if (s->owner->subs[*a].pc)
            return 0;
        s->pc = pc;
        break;
    case 15: {
        int off = s->pc[1];
        s->drawCode = (int *)(s->base + off);
    }
        s->pc = s->pc + 2;
        break;
    case 16: {
        int off = s->pc[1];
        s->frameCode = (int *)(s->base + off);
    }
        s->pc = s->pc + 2;
        break;
    case 17: {
        int off = s->pc[1];
        s->exitCode = (int *)(s->base + off);
    }
        s->pc = s->pc + 2;
        break;
    case 18:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->flags |= *a;
        break;
    case 19:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->flags |= *a;
        break;
    case 20: {
        ScriptView *n;
        s->pc = s->pc + 1;
        n = new ScriptView;
        Script_LoadFile(n, s->str);
        s->res = (int)n;
        s->res2 = (int)n;
        SKIP_STR(s->pc);
        break;
    }
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Script_Dtor((int)((ScriptView *)*a), 3);
        break;
    case 22:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Script_Update((ScriptView *)*a, 1);
        break;
    case 23:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (*a != 0) {
            s->owner->vars = (int *)*a;
            s->owner->varCount = *b;
            s->res = 1;
            s->flags |= 0x40;
            s->res2 = 1;
        } else {
            s->owner->varCount = *c;
            s->owner->vars = (int *)Mem_NewArray(s->owner->varCount << 2);
            memset(s->vars, 0, s->owner->varCount << 2);
            s->res = 0;
            s->res2 = 0;
        }
        break;
    case 24: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = (int)s->owner->subs[*a].pc;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 25: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = s->owner->flags & *a;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 26:
        s->drawCode = 0;
        s->pc = s->pc + 1;
        break;
    case 27:
        s->frameCode = 0;
        s->pc = s->pc + 1;
        break;
    case 28:
        s->exitCode = 0;
        s->pc = s->pc + 1;
        break;
    case 50: {
        int n;
        pc = s->pc + 1;
        s->pc = pc;
        n = strlen(s->str) + 1;
        s->pc = pc + ((n + 3) & ~3) / 4;
        break;
    }
    case 51:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 52:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 53:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = pc;
    case 54:
        s->pc = s->pc + 2;
        break;
    case 55:
        s->pc = s->pc + 2;
        break;
    case 98: {
        int n;
        pc = s->pc + 1;
        s->pc = pc;
        n = strlen(s->str) + 1;
        pc += ((n + 3) & ~3) / 4;
        s->pc = pc;
        n = strlen(s->str) + 1;
        s->pc = pc + ((n + 3) & ~3) / 4;
        break;
    }
    case 99:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 100: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a == *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 101: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a != *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 102: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a < *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 103: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a <= *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 104: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a > *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 105: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a >= *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    }
    return s->pc;
}

struct Rng {
    unsigned int s;

    Rng() : s(rand()) {}

    unsigned short next()
    {
        s = s * 0x343FD + 0x269EC3;
        return (s >> 16) & 0x7FFF;
    }
};

int *ScriptOp_Flow(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        if (s->res != 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 2:
        if (s->res == 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 3:
        if (s->res <= 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 4:
        if (s->res < 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 5:
        if (s->res >= 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 6:
        if (s->res > 0) {
            s->pc += 2;
            return s->pc;
        }
        break;
    case 20:
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 21:
        if (s->res != 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 22:
        if (s->res == 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 23:
        if (s->res <= 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 24:
        if (s->res < 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 25:
        if (s->res >= 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 26:
        if (s->res > 0) {
            s->pc += 2;
            return s->pc;
        }
        s->stack[s->depth++] = s->pc + 2;
        break;
    case 30:
        if (s->depth == 0)
            return 0;
        s->depth--;
        s->pc = s->stack[s->depth];
        return s->pc;
    case 31:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (*b >= *a || *b < 0)
            s->pc += *a;
        else {
            int off = s->pc[*b];
            s->pc = (int *)(s->base + off);
        }
        return s->pc;
    case 32:
        s->pc = Script_ReadOpOperands2(s, s->pc, &c, &d);
        if (*d >= *c || *d < 0) {
            s->pc += *c;
        } else {
            s->stack[s->depth++] = s->pc + *c;
            s->pc = (int *)(s->base + s->pc[*d]);
        }
        return s->pc;
    case 33: {
        int sum = 0;
        int i;
        int n;
        int t;
        int *p;
        int tgt;
        s->pc = Script_ReadOpOperand(s, s->pc, &e);
        for (i = 0; i < *e; i++)
            sum += s->pc[i * 2];
        Rng r;
        int v = r.next() % sum;
        p = s->pc;
        i = 0;
        for (t = v - *p; t >= 0; t -= *p) {
            p += 2;
            i++;
        }
        n = *e;
        if (i >= n) {
            int k = n - 1;
            p = s->pc + k * 2;
        }
        tgt = p[1];
        if (tgt != 0)
            s->pc = (int *)(s->base + tgt);
        else
            s->pc += n * 2;
        return s->pc;
    }
    case 34: {
        int v = s->pc[2];
        if (s->res2 != v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 35: {
        int v = s->pc[2];
        if (s->res2 == v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 36: {
        int v = s->pc[2];
        if (s->res2 <= v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 37: {
        int v = s->pc[2];
        if (s->res2 < v) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 38: {
        int v = s->pc[2];
        if (v <= s->res2) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    case 39: {
        int v = s->pc[2];
        if (v < s->res2) {
            s->pc += 3;
            return s->pc;
        }
    } break;
    default:
        break;
    }
    {
        int off = s->pc[1];
        s->pc = (int *)(s->base + off);
    }
    return s->pc;
}

int *ScriptOp_Memory(Script *s)
{
    int *a;
    int *b;
    float *fa;
    float *fb;
    float *fc;
    float *fd;
    float *fe;
    float *ff;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a - *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 1: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *b;
        s->res = v;
        *a = v;
        s->res2 = v;
        break;
    }
    case 2: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a & *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 3: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a & *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 4: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a | *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 5: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a ^ *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 6: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = ~*b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 7: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a + *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 8: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a - *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 9: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a * *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 10: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a / *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 11: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a % *b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 12: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int v = *a & ~*b;
        *a = v;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 13: {
        s->pc = Script_ReadOpOperands2(s, s->pc, (int **)&fa, (int **)&fb);
        float v = *fa + *fb;
        int iv = (int)v;
        *fa = v;
        s->res = iv;
        s->res2 = iv;
        break;
    }
    case 20: {
        s->pc = Script_ReadOpOperands2(s, s->pc, (int **)&fc, (int **)&fd);
        int v = (int)(*fc - *fd);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 21: {
        s->pc = Script_ReadOpOperands2(s, s->pc, (int **)&fe, (int **)&ff);
        int v = (int)*ff;
        *fe = *ff;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 22: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Rng r;
        int v = r.next() % *a;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 23:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        *a = *a >> *b;
        break;
    case 24:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        *a = *a << *b;
        break;
    case 25: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int lo = *a;
        int d = *b - lo;
        Rng r;
        int v = d + r.next() % lo;
        s->res = v;
        s->res2 = v;
        break;
    }
    }
    return s->pc;
}

int *ScriptOp_Compare(Script *s)
{
    int x = Script_Arg(s, s->pc[1]);
    int y = Script_Arg(s, s->pc[2]);
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0:
        if (x != y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 1:
        if (x == y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 2:
        if (x >= y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 3:
        if (x > y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 4:
        if (x <= y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 5:
        if (x < y) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 6:
        if ((x & y) == 0) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 7:
        if ((x & y) != 0) {
            s->pc = pc + 4;
            return pc + 4;
        }
        break;
    case 8:
        if (y >= x || y < 0) {
            int k = (x + 3) * 4;
            s->pc = (int *)((char *)pc + k);
        } else {
            int off = (pc + 3)[y];
            s->pc = (int *)(s->base + off);
        }
        return s->pc;
    }
    {
        int off = pc[3];
        pc = (int *)(s->base + off);
    }
    s->pc = pc;
    return pc;
}

typedef struct Cell {
    float a;
    float b;
    float x;
    float y;
    float z;
    unsigned int flags;
    char p[8];
} Cell;

typedef struct Row {
    unsigned int flags;
    char pad[0x34 - 4];
    Cell c[13];
    char tail[480 - 0x34 - 13 * 32];
} Row;

int *ScriptOp_21(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].c[j].b = ((Row *)s->owner->tasks)[i].c[j].a = (float)v;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000000;
        ((Row *)s->owner->tasks)[i].flags |= 3;
        s->pc += 4;
        break;
    }
    case 1: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimatePos(s, a, b, c, d, 0);
        s->pc += 5;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimatePos(s, a, b, c, d, 1);
        s->pc += 5;
        break;
    }
    case 3: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimatePos(s, a, b, c, d, 2);
        s->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int x = Script_Arg(s, s->pc[3]);
        int y = Script_Arg(s, s->pc[4]);
        int z = Script_Arg(s, s->pc[5]);
        ((Row *)s->owner->tasks)[i].c[j].x = (float)x;
        ((Row *)s->owner->tasks)[i].c[j].y = (float)y;
        ((Row *)s->owner->tasks)[i].c[j].z = (float)z;
        ((Row *)s->owner->tasks)[i].c[j].flags &= ~0x3F;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000008;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        s->pc += 6;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int z = Script_Arg(s, s->pc[3]);
        ((Row *)s->owner->tasks)[i].c[j].z = (float)z;
        ((Row *)s->owner->tasks)[i].c[j].flags &= ~0x3F;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000020;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int x = Script_Arg(s, s->pc[3]);
        int y = Script_Arg(s, s->pc[4]);
        int z = Script_Arg(s, s->pc[5]);
        ((Row *)s->owner->tasks)[i].c[j].x = (float)x;
        ((Row *)s->owner->tasks)[i].c[j].y = (float)y;
        ((Row *)s->owner->tasks)[i].c[j].z = (float)z / 100.0f;
        ((Row *)s->owner->tasks)[i].c[j].flags &= ~0x3F;
        ((Row *)s->owner->tasks)[i].c[j].flags |= 0x80000008;
        ((Row *)s->owner->tasks)[i].flags |= 1;
        s->pc += 6;
        break;
    }
    case 50: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int k = Script_VarIndex(s, s->pc[3]);
        s->owner->vars[k] = (int)((Row *)s->owner->tasks)[i].c[j].b;
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}

int *ScriptOp_22(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].scale[j].current = (float)v;
        ((RenderTask *)s->owner->tasks)[i].scale[j].flags &= ~7;
        ((RenderTask *)s->owner->tasks)[i].scale[j].flags |= 0x80000000;
        ((RenderTask *)s->owner->tasks)[i].flags |= 3;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        RenderTask_AnimateScale(s, a, b, c, d, e, 0);
        pc = s->pc + 6;
        s->pc = pc;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        RenderTask_AnimateScale(s, a, b, c, d, e, 1);
        pc = s->pc + 6;
        s->pc = pc;
        break;
    }
    case 3: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        RenderTask_AnimateScale(s, a, b, c, d, e, 2);
        pc = s->pc + 6;
        s->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_23(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].rotation[j].current = (float)v;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags &= ~0xF;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags |= 0x80000000;
        ((RenderTask *)s->owner->tasks)[i].flags |= 3;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].rotation[j].from = (float)v;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags &= ~0xF;
        ((RenderTask *)s->owner->tasks)[i].rotation[j].flags |= 0x80000001;
        ((RenderTask *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int angle = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimateRot(s, angle, b, c, d, 1);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    case 3: {
        int angle = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimateRot(s, angle, b, c, d, 2);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    case 4: {
        int angle = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        RenderTask_AnimateRot(s, angle, b, c, d, 3);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_RenderAnim(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((MobPart *)s->owner->tasks)[i].color.word = v;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 3;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((MobPart *)s->owner->tasks)[i].colorFrom.word = ((MobPart *)s->owner->tasks)[i].color.word;
        ((MobPart *)s->owner->tasks)[i].colorTo.word = a;
        ((MobPart *)s->owner->tasks)[i].colorDuration = b;
        ((MobPart *)s->owner->tasks)[i].colorTime = 0;
        ((MobPart *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)s->owner->tasks)[i].colorFlags |= 1;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((MobPart *)s->owner->tasks)[i].colorFrom.word = ((MobPart *)s->owner->tasks)[i].color.word;
        ((MobPart *)s->owner->tasks)[i].colorTo.word = a;
        ((MobPart *)s->owner->tasks)[i].colorDuration = b;
        ((MobPart *)s->owner->tasks)[i].colorTime = 0;
        ((MobPart *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)s->owner->tasks)[i].colorFlags |= 2;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((MobPart *)s->owner->tasks)[i].colorFrom.word = ((MobPart *)s->owner->tasks)[i].color.word;
        ((MobPart *)s->owner->tasks)[i].colorTo.word = a;
        ((MobPart *)s->owner->tasks)[i].colorDuration = b;
        ((MobPart *)s->owner->tasks)[i].colorTime = 0;
        ((MobPart *)s->owner->tasks)[i].colorFlags &= ~0xF;
        ((MobPart *)s->owner->tasks)[i].colorFlags |= 8;
        ((MobPart *)s->owner->tasks)[i].flags |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_Motion(Script *s)
{
    int x;
    int y;
    int *a;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        s->pc += 3;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        {
            int off = s->pc[3];
            ((RenderTask *)s->owner->tasks)[i].data = (s->base + off);
        }
        s->pc += 4;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        ((RenderTask *)s->owner->tasks)[i].param = (TextScroll *)y;
        s->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int v;
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        v = Script_Arg(s, s->pc[4]);
        ((RenderTask *)s->owner->tasks)[i].type = x;
        ((RenderTask *)s->owner->tasks)[i].param = (TextScroll *)y;
        ((RenderTask *)s->owner->tasks)[i].param2 = v;
        s->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].param = (TextScroll *)x;
        s->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].param2 = x;
        s->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        ((RenderTask *)s->owner->tasks)[i].param3 = x;
        s->pc += 3;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].param = (TextScroll *)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].param2 = (int)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].param3 = (int)(s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].data = (s->base + off);
        }
        s->pc += 3;
        break;
    }
    case 11: {
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        i = Script_Arg(s, *s->pc);
        {
            int off = *a;
            ((RenderTask *)s->owner->tasks)[i].data = s->base + off;
        }
        s->pc += 1;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        ((RenderTask *)s->owner->tasks)[i].data = 0;
        s->pc += 2;
        break;
    }
    case 50: {
        int i = Script_Arg(s, s->pc[1]);
        int n;
        TextScroll *f;
        ((RenderTask *)s->owner->tasks)[i].type = 9;
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].data = (s->base + off);
        }
        {
            int off = s->pc[3];
            ((RenderTask *)s->owner->tasks)[i].param = (TextScroll *)(s->base + off);
        }
        f = (TextScroll *)(((RenderTask *)s->owner->tasks)[i].param);
        n = 0;
        f->position = 0;
        Text_Parse(
            (char *)(((RenderTask *)s->owner->tasks)[i].data), f->width, f->height, f->wrap, -1, 0, &n, 0, 0, 0, 10);
        s->res = n;
        s->res2 = n;
        s->pc += 4;
        break;
    }
    case 51: {
        int i = Script_Arg(s, s->pc[1]);
        int r = TextTask_GetPos(&((RenderTask *)s->owner->tasks)[i]);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 52: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetFadeSpan(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 53: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetCharDelay(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 54: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetPos(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 55: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetWrap(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 56: {
        int i = Script_Arg(s, s->pc[1]);
        int n;
        TextScroll *f;
        {
            int off = s->pc[2];
            ((RenderTask *)s->owner->tasks)[i].param = (TextScroll *)(s->base + off);
        }
        f = (TextScroll *)(((RenderTask *)s->owner->tasks)[i].param);
        n = 0;
        f->position = 0;
        Text_Parse(
            (char *)(((RenderTask *)s->owner->tasks)[i].data), f->width, f->height, f->wrap, -1, 0, &n, 0, 0, 0, 10);
        s->res = n;
        s->res2 = n;
        s->pc += 3;
        break;
    }
    case 57: {
        int n;
        x = Script_Arg(s, s->pc[2]);
        n = 0;
        {
            int off = s->pc[1];
            Text_Parse(s->base + off, 14, 14, x, -1, 0, &n, 0, 0, 0, 10);
        }
        s->res = n;
        s->res2 = n;
        s->pc += 3;
        break;
    }
    case 58: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        TextTask_SetAlign(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 3;
        break;
    }
    case 59: {
        int o1 = s->pc[1];
        ScriptOp_Motion59Stub(s->base + o1, s->base + s->pc[2]);
    }
        s->pc += 3;
        break;
    case 60: {
        int off = s->pc[1];
        int r = ScriptOp_Motion60Stub(s->base + off);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 61: {
        int i = Script_Arg(s, s->pc[1]);
        int v;
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        v = Script_Arg(s, s->pc[4]);
        ScriptOp_Motion61Stub(s, &((RenderTask *)s->owner->tasks)[i], x, y, v);
        s->pc += 5;
        break;
    }
    case 62: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        ScriptOp_Motion62Stub(s, (char *)(((RenderTask *)s->owner->tasks)[i].data), x, y);
        s->pc += 4;
        break;
    }
    case 63: {
        int i = Script_Arg(s, s->pc[1]);
        int r = RenderTask_GetMobId(&((RenderTask *)s->owner->tasks)[i]);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 64: {
        int i = Script_Arg(s, s->pc[1]);
        float fx, fy;
        x = Script_VarIndex(s, s->pc[2]);
        y = Script_VarIndex(s, s->pc[3]);
        DialogBox_DrawFullScreenArrow(s, (Item *)(&((RenderTask *)s->owner->tasks)[i]), &fx, &fy);
        s->owner->vars[x] = (int)fx;
        s->owner->vars[y] = (int)fy;
        s->pc += 4;
        break;
    }
    case 65: {
        int i = Script_Arg(s, s->pc[1]);
        x = Script_Arg(s, s->pc[2]);
        y = Script_Arg(s, s->pc[3]);
        TextTask_SetSize(&((RenderTask *)s->owner->tasks)[i], x, y);
        s->pc += 4;
        break;
    }
    case 66: {
        int off = s->pc[1];
        ScreenFilter_Set((int)(s->base + off));
    }
        s->pc += 2;
        break;
    case 67: {
        int i = Script_Arg(s, s->pc[1]);
        ScriptOp_Motion67Stub(s, &((RenderTask *)s->owner->tasks)[i]);
        s->pc += 2;
        break;
    }
    case 68: {
        int i = Script_Arg(s, s->pc[1]);
        MessageSpeed_GetRates(&x, &y);
        TextTask_SetFadeSpan(&((RenderTask *)s->owner->tasks)[i], x);
        s->pc += 2;
        break;
    }
    case 69: {
        int i = Script_Arg(s, s->pc[1]);
        MessageSpeed_GetRates(&x, &y);
        TextTask_SetCharDelay(&((RenderTask *)s->owner->tasks)[i], y);
        s->pc += 2;
        break;
    }
    case 70: {
        int i = Script_Arg(s, s->pc[1]);
        RenderTask *rows;
        RenderTask *r;
        TextScroll *f, *g;
        int *p;
        x = Script_Arg(s, s->pc[2]);
        rows = ((RenderTask *)s->owner->tasks);
        r = &rows[i];
        f = (TextScroll *)r->param;
        g = (TextScroll *)rows[x].param;
        if (f && g) {
            int w1, w2;
            Text_Parse((char *)r->data, f->width, f->height, f->wrap, -1, &w1, 0, 0, 0, 0, 10);
            Text_Parse((char *)(((RenderTask *)s->owner->tasks)[x].data), g->width, g->height, g->wrap, -1, &w2, 0, 0,
                0, 0, 10);
            int b = w2 < w1;
            p = s->pc + 3;
            s->res2 = b ? (s->res = w1) : (s->res = w2);
        } else {
            s->res = 0;
            s->res2 = 0;
            p = s->pc + 3;
        }
        s->pc = p;
        break;
    }
    case 71: {
        int i = Script_Arg(s, s->pc[1]);
        DialogBox_SetOutline(i);
        s->pc += 2;
        break;
    }
    }
    return s->pc;
}

typedef struct RowLayout {
    char p[0x88];
    RenderTask *rows;
} RowLayout;

typedef struct ExtDataRow {
    char p0[0x1C];
    RowLayout *layout;
    int type;
    int param;
    char tail[0x1B8];
} ExtDataRow;

typedef struct Names {
    char p[0x10];
    char *names;
} Names;

int *ScriptOp_ExtData(Script *s)
{
    int *pc;
    Vec3A v;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        LayoutRes_Load((const char *)(s->pc + 3), a, (void *)b);
        pc = s->pc;
        n = strlen((const char *)(pc + 3)) + 1;
        pc += ((n + 3) & ~3) / 4 + 3;
        s->pc = pc;
        break;
    }
    case 1:
        LayoutRes_Unload(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        ((ExtDataRow *)s->owner->tasks)[i].type = 10;
        ((ExtDataRow *)s->owner->tasks)[i].layout = (RowLayout *)LayoutRes_Get(a, b);
        ((ExtDataRow *)s->owner->tasks)[i].param = 0;
        if (a == 0x34 || a == 0x35)
            ((ExtDataRow *)s->owner->tasks)[i].type = 0x1D;
        s->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        RowLayout *l = ((ExtDataRow *)s->owner->tasks)[i].layout;
        if (l)
            LayoutRes_ReturnCopy(a, (Script *)l);
        s->pc += 3;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetFrame((Script *)(((ExtDataRow *)s->owner->tasks)[i].layout), a);
        s->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetPriority((Script *)(((ExtDataRow *)s->owner->tasks)[i].layout), a);
        s->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int a = Script_Arg(s, s->pc[3]);
        ((ExtDataRow *)s->owner->tasks)[i].layout->rows[j].link = a;
        s->pc += 4;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        int z = Script_Arg(s, s->pc[4]);
        RowLayout *l = ((ExtDataRow *)s->owner->tasks)[i].layout;
        v.x = (float)x;
        v.y = (float)y;
        v.z = (float)z;
        Mob_MoveRootParts((Script *)l, &v);
        s->pc += 5;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        Script_Arg(s, s->pc[3]);
        ((ExtDataRow *)s->owner->tasks)[i].layout->rows[j].flags |= 0x400;
        s->pc += 4;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        Script_Arg(s, s->pc[3]);
        ((ExtDataRow *)s->owner->tasks)[i].layout->rows[j].flags &= ~0x400;
        s->pc += 4;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        int c = Script_Arg(s, s->pc[4]);
        Mob_SetPartImage((Script *)(((ExtDataRow *)s->owner->tasks)[i].layout), a, b, c);
        s->pc += 5;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        Mob_SetPartFrame((Script *)(((ExtDataRow *)s->owner->tasks)[i].layout), a, b);
        s->pc += 4;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetPartFlags((Script *)(((ExtDataRow *)s->owner->tasks)[i].layout), a);
        s->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_ClearPartFlags((Script *)(((ExtDataRow *)s->owner->tasks)[i].layout), a);
        s->pc += 3;
        break;
    }
    case 14: {
        int n = Script_Arg(s, s->pc[1]);
        if (((Names *)g_ScriptContext.extData)->names == 0) {
            ((Names *)g_ScriptContext.extData)->names = (char *)Mem_NewArray(n << 5);
            memset(((Names *)g_ScriptContext.extData)->names, 0, n << 5);
        }
        s->pc += 2;
        break;
    }
    case 15: {
        int n;
        int i = Script_Arg(s, s->pc[1]);
        strcpy(((Names *)g_ScriptContext.extData)->names + i * 32, (const char *)(s->pc + 2));
        pc = s->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += ((n + 3) & ~3) / 4 + 2;
        s->pc = pc;
        break;
    }
    }
    return s->pc;
}

typedef struct Res {
    char p[0x84];
    int count;
} Res;

int *ScriptOp_MobCtrl(Script *s)
{
    int *pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int v = Script_Arg(s, s->pc[1]);
        ResTable_Add((const char *)(s->pc + 2), v);
        pc = s->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += ((n + 3) & ~3) / 4 + 2;
        s->pc = pc;
        break;
    }
    case 1:
        ResTable_Remove(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        Res *r = (Res *)((RenderTask *)s->owner->tasks)[i].data;
        ((RenderTask *)s->owner->tasks)[i].param = Mob_CreateOrFail(v, (Script *)r, r->count, 0, 0);
        s->pc += 3;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        if (m) {
            Mob_Delete(m);
            ((RenderTask *)s->owner->tasks)[i].param = 0;
        }
        s->pc += 2;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->packs[j] = v;
        s->pc += 4;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        Mob_Play(m, -1, a, 0);
        if (on)
            m->flags |= 1;
        else
            m->flags &= ~1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        RenderTask *r = &((RenderTask *)s->owner->tasks)[i];
        Mob *m = (Mob *)r->param;
        if (r->frame == -1) {
            s->pc += 2;
            return 0;
        }
        if (!(m->flags & 1) && !(m->flags & 2))
            return 0;
        s->pc += 2;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->flags |= v;
        s->pc += 3;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int v = Script_Arg(s, s->pc[2]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->flags &= ~v;
        s->pc += 3;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        Mob_SetTime(((Mob *)((RenderTask *)s->owner->tasks)[i].param), v);
        s->pc += 3;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        ((Mob *)((RenderTask *)s->owner->tasks)[i].param)->step = v;
        s->pc += 3;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        s->res = 1;
        s->res2 = 1;
        if (!(m->flags & 1) && !(m->flags & 2)) {
            s->res = 0;
            s->res2 = 0;
        }
        s->pc += 2;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int on = Script_Arg(s, s->pc[3]);
        Mob *m = ((Mob *)((RenderTask *)s->owner->tasks)[i].param);
        if (m->animIndex != a) {
            Mob_Play(m, -1, a, 0);
            if (on)
                m->flags |= 1;
            else
                m->flags &= ~1;
        }
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}

typedef struct Btn {
    int f0;
    int state;
} Btn;

typedef struct Pad {
    char p[8];
    Btn btn[1];
} Pad;

extern "C" {
extern Pad g_Pad;
}

int *ScriptOp_10(Script *s)
{
    int *a;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int st, r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        st = g_Pad.btn[*a].state;
        r = 0;
        if (st == 0 || st == 1)
            r = 1;
        r = (unsigned char)r;
        s->res = r;
        s->res2 = r;
        break;
    }
    case 1: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = (unsigned char)(g_Pad.btn[*a].state == 0);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 2: {
        int st, r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        st = g_Pad.btn[*a].state;
        r = 0;
        if (st == 2 || st == 3)
            r = 1;
        r = (unsigned char)r;
        s->res = r;
        s->res2 = r;
        break;
    }
    case 3: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = (unsigned char)(g_Pad.btn[*a].state == 2);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 4: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Pad_IsFastRepeat((PadRepeat *)&g_Pad, *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    }
    return s->pc;
}

int *ScriptOp_12(Script *s)
{
    return s->pc;
}

int *ScriptOp_0E(Script *s)
{
    int *pc = s->pc;
    int *a;
    int *b;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n = strlen(s->str + 4) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        s->pc = pc;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        File_Free((void *)(g_FieldObjScripts[g_ScriptContext.object->scriptId].vars[*a]));
        pc = s->pc;
        break;
    case 0x14:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        Collision_Delete((Collision *)*a);
        pc = s->pc;
        break;
    case 0x15:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        Collision_SetEnabled((Collision *)*a, *b != 0);
        pc = s->pc;
        break;
    }
    return pc;
}

int *ScriptOp_Pak(Script *s)
{
    int *a;
    int *b;
    char buf[32];
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        s->pc = Script_ReadOpOperand(s, pc, &a);
        Pak_Request(s->pc, *a, -1, 0, 0);
        pc = s->pc;
        n = strlen((const char *)pc) + 1;
        pc += ((n + 3) & ~3) / 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int v = Pak_PendingCount();
        s->res = v;
        s->res2 = v;
        pc = s->pc + 1;
        s->pc = pc;
        break;
    }
    case 2:
        pc = Script_ReadOpOperands2(s, pc, &a, &b);
        s->pc = pc;
        ObjFile_ReleaseByFlags(*a, *b);
        pc = s->pc;
        break;
    case 3:
        if (Pak_PendingCount())
            return 0;
        pc = s->pc + 1;
        s->pc = pc;
        break;
    case 10: {
        int n = Day_GetRound();
        if (n == -1)
            sprintf(buf, D_08A1D950, g_Save.chapter);
        else
            sprintf(buf, D_08A1D95C, n);
        criFs_BeginGroup(buf, 0);
        pc = s->pc + 1;
        s->pc = pc;
        break;
    }
    case 11:
        criFs_EndGroup();
        pc = s->pc + 1;
        s->pc = pc;
        break;
    case 12: {
        int n;
        Pak_Release(pc + 1);
        pc = s->pc;
        n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        s->pc = pc;
        break;
    }
    }
    return pc;
}

int *ScriptOp_0D(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), 1);
        s->pc++;
        break;
    case 1:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), 0);
        s->pc++;
        break;
    case 2: {
        int v = SystemDialog_IsBusy(g_SystemDialog);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 3:
        s->res = 0;
        s->res2 = 0;
        if (SaveDialog_GetResult((SaveDialog *)(((SaveDialogTask *)g_SystemDialog->saveDialog)->dialog), 0) == 0) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc++;
        break;
    }
    return s->pc;
}

int *ScriptOp_0C(Script *s)
{
    int *pc = s->pc;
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
        s->pc += 4;
        break;
    case 1:
        s->pc = pc + 1;
        break;
    }
    return s->pc;
}

typedef struct Ch {
    char p[0x20];
    int id;
    char t[0x40 - 0x24];
} Ch;

inline void PlayVoice(Sound *g, int id, int ch, unsigned char z, int x, int y)
{
    Sound_PlayVoice((SoundView *)g, id, ch, z, x, y);
}

int *ScriptOp_Sound(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        int ch = *a;
        Ch *arr = ((Ch *)&g_Sound->channels);
        if (arr[ch].id != *b) {
            PlayVoice(g_Sound, *b, ch, 0, *c, *d);
        } else {
            int v = *d;
            Sound_ApplyStreamVolume((Sound *)g_Sound, *b, v);
        }
        break;
    }
    case 1: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_StopVoice((Sound *)g_Sound, x, y);
        break;
    }
    case 4: {
        int x;
        int *pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        if (Sound_IsStreamPlaying((Sound *)g_Sound, x) == 1)
            return 0;
        s->pc = pc;
        break;
    }
    case 5: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        r = Sound_IsStreamPlaying((Sound *)g_Sound, x);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 6: {
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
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
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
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
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        r = Sound_LoadBank((Sound *)g_Sound, x);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 21: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        r = Sound_FreeBank((Sound *)g_Sound, x);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 22: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        {
            unsigned char q = 0;
            r = Sound_PlaySe((Sound *)g_Sound, x, 0, y, q, 0, 0x7F, 0x40);
        }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 23: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        Sound_ReleaseSe((int)g_Sound, x, 0);
        break;
    }
    case 24: {
        int x, y, w;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        w = *s->pc;
        {
            unsigned char q = 0;
            r = Sound_PlaySe((Sound *)g_Sound, x, 0, y, q, w, 0x7F, 0x40);
        }
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    }
    case 25: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_ReleaseSe((int)g_Sound, x, y);
        break;
    }
    case 26: {
        int x;
        int *pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        if (SeVoice_IsPlaying(x) == 1)
            return 0;
        s->pc = pc;
        break;
    }
    case 27: {
        int x;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        x = *a;
        {
            unsigned char q = 0;
            r = Sound_PlaySeIndex((Sound *)g_Sound, x, q, 0, 0x7F, 0x40);
        }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 30:
        if (g_Sound)
            Sound_SilenceStreams((Sound *)g_Sound);
        s->pc += 1;
        break;
    case 31:
        Sound_ReleaseAllBanks((Sound *)g_Sound);
        s->pc += 1;
        break;
    case 32: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        Sound_ApplyStreamVolume((Sound *)g_Sound, x, y);
        break;
    }
    case 33: {
        int x, y, z;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        x = *a;
        y = *b;
        z = *c;
        Sound_SetStreamVolume((int)g_Sound, x, y, z);
        break;
    }
    case 34: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        x = *a;
        y = *b;
        {
            unsigned char q = 0;
            r = Sound_PlaySeIndex((Sound *)g_Sound, x, q, y, 0x7F, 0x40);
        }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 35:
        if (g_Save.config.voiceEnabled != 0) {
            int off = s->pc[1];
            int v = *(int *)(s->base + off);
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
        s->pc += 2;
        break;
    case 36: {
        int one = 1;
        if (Sound_GetAt3State(one) == 1)
            return 0;
        s->pc += 1;
        break;
    }
    case 37:
        Sound_StopStream((Sound *)g_Sound);
        s->pc += 1;
        break;
    case 38: {
        int x, y;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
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
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &e);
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
        s->pc = Script_ReadOpOperands2(s, s->pc, &f, &g);
        s->pc = Script_ReadOperand(s, s->pc, &h);
        x = *f;
        z = *h;
        y = *g;
        {
            unsigned char q = 0;
            r = Sound_PlaySeIndex((Sound *)g_Sound, x, q, z, y, 0x40);
        }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 41:
        Sound_StopStream((Sound *)g_Sound);
        s->pc += 1;
        break;
    }
    return s->pc;
}

struct GameCameraView : GameCamera {
    void Set560(bool b) { camAnimPaused = b; }
};

struct Flags {
    unsigned int v;

    void Set(unsigned int m) { v |= m; }
};

struct Target {
    char p[0x84];
    int length;
};

struct __attribute__((aligned(16))) Mtx {
    char p[0x30];
    float x, y, z;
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

extern "C" {
extern void GameCamera_SetFov(GameCameraView *c, float f);
extern void GameCamera_Dolly(GameCameraView *c, Vec3Copy *v, float f);
extern unsigned char GameCamera_IsMoveDone(GameCameraView *c);
extern void GameCamera_ClearMove(GameCameraView *c);
extern void GameCamera_SetMode(GameCameraView *c, int a, int b);
extern int GameCamera_TestModel(GameCameraView *c, int a);
extern void GameCamera_FaceTarget(GameCameraView *c);
extern void GameCamera_StartShake(GameCameraView *c, int a, int b, float f, float g);
extern int GameCamera_IsShaking(GameCameraView *c);
extern void GameCamera_StartOrbit(GameCameraView *c, int a, float f, int b, float g, int d, float h);
extern int GameCamera_IsOrbiting(GameCameraView *c);
extern void GameCamera_SetRoll(GameCameraView *c, float f);
extern void GameCamera_StartRollStep(GameCameraView *c, int a, float f);
extern void GameCamera_StartFovStep(GameCameraView *c, int a, float f);
extern void GameCamera_HaltShake(GameCameraView *c);
extern void GameCamera_StartShakeEx(
    GameCameraView *c, int a, int b, float f, float g, float h, float i, float j, float k);
extern void GameCamera_SetNear(GameCameraView *c, float f);
extern void GameCamera_SetFar(GameCameraView *c, float f);
extern void GameCamera_SetFovNow(GameCameraView *c, float f);
extern void GameCamera_SetRollNow(GameCameraView *c, float f);
extern void GameCamera_ApplyToCamera(GameCameraView *c);
extern void GameCamera_BuildView(GameCameraView *c);
extern void GameCamera_BuildProjection(GameCameraView *c);
extern void GameCamera_ApplyView(GameCameraView *c);
extern void GameCamera_ApplyProjection(GameCameraView *c);
}

inline bool Check()
{
    Target *tg = (*(Target **)&((GameCameraView *)g_Camera)->camAnim);
    if (tg)
        return (float)tg->length <= ((GameCameraView *)g_Camera)->camAnimTime;
    return true;
}

int *ScriptOp_Params(Script *s)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->eye = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 1: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->target = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 2:
        GameCamera_SetFov(((GameCameraView *)g_Camera), ((float *)s->pc)[1] * 0.017453292f);
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    case 3: {
        float a = ((float *)s->pc)[1];
        Vec3Copy d;
        Vec3Copy n;
        ParamsSub(
            d, *(Vec3Copy *)&((GameCameraView *)g_Camera)->target, *(Vec3Copy *)&((GameCameraView *)g_Camera)->eye);
        ParamsNormalize(n, d);
        GameCamera_Dolly(((GameCameraView *)g_Camera), &n, a);
        s->pc += 2;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromEye) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 6: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromTarget) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 7: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToEye) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 8: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToTarget) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 9:
        ((GameCameraView *)g_Camera)->moveFrames = s->pc[1];
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    case 10: {
        int v;
        if (s->pc[1] == 0)
            v = 0;
        else if (s->pc[1] == 1)
            v = 1;
        else
            v = 2;
        ((GameCameraView *)g_Camera)->moveEase = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    }
    case 11:
        if (!GameCamera_IsMoveDone(((GameCameraView *)g_Camera)))
            return 0;
        s->pc += 1;
        break;
    case 12:
        GameCamera_ClearMove(((GameCameraView *)g_Camera));
        s->pc += 1;
        break;
    case 13: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        GameCamera_SetMode(((GameCameraView *)g_Camera), *a, 0);
        break;
    }
    case 14: {
        int *a;
        int *b;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((GameCameraView *)g_Camera)->actorKind = *b;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        break;
    }
    case 15: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->eyeOffset) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 16:
        GameCamera_SetMode(((GameCameraView *)g_Camera), ((GameCameraView *)g_Camera)->prevMode, 0);
        s->pc += 1;
        break;
    case 17: {
        int *a;
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = GameCamera_TestModel(((GameCameraView *)g_Camera), *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 18:
        GameCamera_FaceTarget(((GameCameraView *)g_Camera));
        s->pc += 1;
        break;
    case 19: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->pathEyeBase = v;
        s->pc += 4;
        break;
    }
    case 20: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->pathTargetOffset = v;
        s->pc += 4;
        break;
    }
    case 21: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        ((GameCameraView *)g_Camera)->yawMin = x;
        ((GameCameraView *)g_Camera)->yawMax = y;
    }
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 3;
        break;
    case 22:
        GameCamera_StartShake(
            ((GameCameraView *)g_Camera), s->pc[1], s->pc[2], ((float *)s->pc)[3], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 23:
        if (GameCamera_IsShaking(((GameCameraView *)g_Camera)))
            return 0;
        s->pc += 1;
        break;
    case 24:
        t.x = ((GameCameraView *)g_Camera)->eye.x;
        t.y = ((GameCameraView *)g_Camera)->eye.y;
        t.z = ((GameCameraView *)g_Camera)->eye.z;
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromEye) = t;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        t.x = ((GameCameraView *)g_Camera)->target.x;
        t.y = ((GameCameraView *)g_Camera)->target.y;
        t.z = ((GameCameraView *)g_Camera)->target.z;
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromTarget) = t;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 1;
        break;
    case 25: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ((GameCameraView *)g_Camera)->pathId = *a;
        break;
    }
    case 26:
        GameCamera_StartOrbit(((GameCameraView *)g_Camera), s->pc[1], ((float *)s->pc)[2], s->pc[3],
            ((float *)s->pc)[4], s->pc[5], ((float *)s->pc)[6]);
        s->pc += 7;
        break;
    case 27: {
        int n1 = s->pc[1];
        float a = ((float *)s->pc)[2];
        int n2 = s->pc[3];
        float b = ((float *)s->pc)[4];
        int n3 = s->pc[5];
        float c = ((float *)s->pc)[6];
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
        GameCamera_StartOrbit(((GameCameraView *)g_Camera), n1, r1, n2, r2, n3, r3);
        s->pc += 7;
        break;
    }
    case 28:
        if (GameCamera_IsOrbiting(((GameCameraView *)g_Camera)))
            return 0;
        s->pc += 1;
        break;
    case 29:
        GameCamera_SetRoll(((GameCameraView *)g_Camera), ((float *)s->pc)[1]);
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    case 30: {
        float a = ((float *)s->pc)[1];
        GameCamera_StartRollStep(((GameCameraView *)g_Camera), s->pc[2], a);
    }
        s->pc += 3;
        break;
    case 31: {
        float a = ((float *)s->pc)[1];
        GameCamera_StartFovStep(((GameCameraView *)g_Camera), s->pc[2], a);
    }
        s->pc += 3;
        break;
    case 32: {
        int *a;
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = *a;
        if (v == 13 || v == 1) {
            ((GameCameraView *)g_Camera)->flags |= 0x10;
            ((GameCameraView *)g_Camera)->approachFrames = 5;
        }
        ((GameCameraView *)g_Camera)->prevMode = ((GameCameraView *)g_Camera)->mode;
        ((GameCameraView *)g_Camera)->mode = v;
        GameCamera_HaltShake(((GameCameraView *)g_Camera));
        break;
    }
    case 33:
        ((GameCameraView *)g_Camera)->Set560(s->pc[1] != 0);
        s->pc += 1;
        break;
    case 34: {
        if (!Check())
            return 0;
        s->pc += 1;
        break;
    }
    case 35: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ((GameCameraView *)g_Camera)->flags |= *a;
        break;
    }
    case 36:
        GameCamera_StartShakeEx(((GameCameraView *)g_Camera), 4, s->pc[1], ((float *)s->pc)[2], ((float *)s->pc)[3],
            ((float *)s->pc)[4], ((float *)s->pc)[5], ((float *)s->pc)[6], ((float *)s->pc)[7]);
        s->pc += 8;
        break;
    case 37: {
        Actor *act = Actor_FindByName((char *)(s->pc + 1));
        {
            int *p = s->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        if (act) {
            Vec3WA v;
            Mtx m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById(&act->model, 2, &m);
            v.x = m.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + cosf(ang) * ((float *)s->pc)[0];
            ((GameCameraView *)g_Camera)->eye = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 38: {
        Actor *act = Actor_FindByName((char *)(s->pc + 1));
        {
            int *p = s->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        if (act) {
            Vec3WA v;
            Mtx m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById(&act->model, 2, &m);
            v.x = m.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + cosf(ang) * ((float *)s->pc)[0];
            ((GameCameraView *)g_Camera)->target = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 39: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1] * 0.017453292f;
        v.y = ((float *)s->pc)[2] * 0.017453292f;
        v.z = ((float *)s->pc)[3] * 0.017453292f;
        ((GameCameraView *)g_Camera)->angles = v;
        s->pc += 4;
        break;
    }
    case 40: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ((GameCameraView *)g_Camera)->smoothFrame = *a;
        break;
    }
    case 41: {
        int *a;
        FieldObj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = FieldObj_FindByName((const char *)(s->pc + 2), *a);
        if (o) {
            float ang = o->rotation.y;
            Vec3WA v;
            v.x = o->position.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = o->position.y + ((float *)s->pc)[1];
            v.z = o->position.z + cosf(ang) * ((float *)s->pc)[0];
            (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToEye) = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        p = s->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 2 * sizeof(int)));
        }
        break;
    }
    case 42: {
        int *a;
        FieldObj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = FieldObj_FindByName((const char *)(s->pc + 2), *a);
        if (o) {
            float ang = o->rotation.y;
            Vec3WA v;
            v.x = o->position.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = o->position.y + ((float *)s->pc)[1];
            v.z = o->position.z + cosf(ang) * ((float *)s->pc)[0];
            (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToTarget) = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        p = s->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 2 * sizeof(int)));
        }
        break;
    }
    case 43:
        if (((GameCameraView *)g_Camera))
            GameCamera_HaltShake(((GameCameraView *)g_Camera));
        s->pc += 1;
        break;
    case 44: {
        float a = ((float *)s->pc)[1];
        if (((GameCameraView *)g_Camera))
            GameCamera_SetNear(((GameCameraView *)g_Camera), a);
    }
        s->pc += 2;
        break;
    case 45: {
        float a = ((float *)s->pc)[1];
        if (((GameCameraView *)g_Camera))
            GameCamera_SetFar(((GameCameraView *)g_Camera), a);
    }
        s->pc += 2;
        break;
    case 46:
        if (((GameCameraView *)g_Camera))
            GameCamera_SetNear(((GameCameraView *)g_Camera), 0.4f);
        s->pc += 1;
        break;
    case 47:
        if (((GameCameraView *)g_Camera))
            GameCamera_SetFar(((GameCameraView *)g_Camera), 10000.0f);
        s->pc += 1;
        break;
    case 48: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        float z = ((float *)s->pc)[3];
        Actor *act = Actor_FindByName((const char *)(s->pc + 4));
        if (act) {
            Vec3WA v;
            v.x = ((float *)Actor_BackupPos(act))[0] + x;
            v.y = ((float *)Actor_BackupPos(act))[1] + y;
            v.z = ((float *)Actor_BackupPos(act))[2] + z;
            GameCamera_SetMode(((GameCameraView *)g_Camera), 5, 0);
            ((GameCameraView *)g_Camera)->eye = v;
        }
        {
            int *p = s->pc;
            int n;
            s->pc = p + 4;
            n = strlen(s->str) + 1;
            s->pc = p + 4 + ((n + 3) & ~3) / 4;
        }
        break;
    }
    case 49: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        float z = ((float *)s->pc)[3];
        Actor *act = Actor_FindByName((const char *)(s->pc + 4));
        if (act) {
            Vec3WA v;
            v.x = ((float *)Actor_BackupPos(act))[0] + x;
            v.y = ((float *)Actor_BackupPos(act))[1] + y;
            v.z = ((float *)Actor_BackupPos(act))[2] + z;
            ((GameCameraView *)g_Camera)->target = v;
        }
        {
            int *p = s->pc;
            int n;
            s->pc = p + 4;
            n = strlen(s->str) + 1;
            s->pc = p + 4 + ((n + 3) & ~3) / 4;
        }
        break;
    }
    case 50:
        GameCamera_SetFovNow(((GameCameraView *)g_Camera), ((float *)s->pc)[1] * 0.017453292f);
        s->pc += 2;
        break;
    case 51:
        GameCamera_SetRollNow(((GameCameraView *)g_Camera), ((float *)s->pc)[1]);
        s->pc += 2;
        break;
    case 52: {
        Flags *fl;
        GameCamera_ApplyToCamera(((GameCameraView *)g_Camera));
        GameCamera_BuildView(((GameCameraView *)g_Camera));
        GameCamera_BuildProjection(((GameCameraView *)g_Camera));
        GameCamera_ApplyView(((GameCameraView *)g_Camera));
        GameCamera_ApplyProjection(((GameCameraView *)g_Camera));
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        fl = ((Flags *)&((GameCameraView *)g_Camera)->camera);
        if (fl) {
            fl->Set(1);
            fl->Set(2);
        }
        s->pc += 1;
        break;
    }
    case 53:
        ((GameCameraView *)g_Camera)->flags |= 0x80;
        s->pc += 1;
        break;
    }
    return s->pc;
}

void ScriptOp_PlayMotionOf(Script *s, int on, int keep, int two)
{
    int *a;
    int *b;
    Actor *act;
    Actor *tgt;
    char *p;
    int n;
    s->str = (char *)Script_ReadOpOperands2(s, s->pc, &a, &b);
    act = Actor_FindByName(s->str);
    tgt = act;
    p = s->str;
    n = strlen(p) + 1;
    s->pc = (int *)p + ((n + 3) & ~3) / 4;
    if (two) {
        tgt = Actor_FindByName(s->str);
        if (!tgt)
            tgt = act;
        p = s->str;
        n = strlen(p) + 1;
        s->pc = (int *)p + ((n + 3) & ~3) / 4;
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

int *ScriptOp_31(Script *s)
{
    if (((*s->pc >> 8) & 0xFF) == 0) {
        int v = FieldStatus_GetFlags();
        s->res = v;
        s->res2 = v;
        s->pc++;
    }
    return s->pc;
}

int *ScriptOp_33(Script *s)
{
    if (((*s->pc >> 8) & 0xFF) == 5) {
        int v = func_08806D18();
        s->res = v;
        s->res2 = v;
        s->pc++;
    }
    return s->pc;
}

typedef struct Inv {
    int f0;
    int count;
} Inv;

int *ScriptOp_1C(Script *s)
{
    int *a;
    int *b;
    int *c;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 1: {
        int v = Item_CountOwnedInCategory(2);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 0x32: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = Inventory_GetFreeSpace(*a, *b);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 0x33: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        v = Inventory_Add(*a, *b, *c);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 0x34: {
        Inv *inv;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->res = 0;
        s->res2 = 0;
        inv = (Inv *)Item_GetInv(*a, *b);
        if (inv != 0) {
            s->res = inv->count;
            s->res2 = inv->count;
        }
        break;
    }
    }
    return s->pc;
}

int *ScriptOp_Money(Script *s)
{
    int *val = 0;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        s->res = 0;
        s->res2 = 0;
        {
            int m = g_Save.money;
            r = *val < m;
        }
        s->res = r;
        s->res2 = r;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        g_Save.money += *val;
        break;
    case 2:
        s->pc = Script_ReadOpOperand(s, s->pc, &val);
        g_Save.money = *val;
        break;
    }
    return s->pc;
}

struct Field {
    char p[0x80];
    Script sub[2];
};

struct FieldSceneSub {
    char p[0x1C0];
    unsigned char b0, b1, b2, b3;

    void Set0(bool v) { b0 = v; }

    void Set1(bool v) { b1 = v; }

    void Set2(bool v) { b2 = v; }

    void Set3(bool v) { b3 = v; }
};

struct Ent {
    unsigned int flags;
    char p4[0xC];
    FieldSceneSub sub;
    char rest[0x4EC];
};

struct ObjList {
    FieldModel **items;
    char p4[4];
    void *design;
};

struct Copy4 {
    float a, b, c;
    int d;
};

struct Pos {
    char p[0x10];
    float x, y, z;
    char p1C[4];
    float directionX, directionY, directionZ;
    char p2C[4];
    int shadowColor;
};

extern "C" {
extern Field *Field_Get(void);
extern Pos *BgField_GetLight(void);
extern Ent *BgField_GetModels(void);
extern ObjList *BgField_GetMap(void);
}

#define SKIPAT(o)                                                                                                      \
    do {                                                                                                               \
        int *p_ = s->pc;                                                                                               \
        int n_ = strlen((const char *)(p_ + (o))) + 1;                                                                 \
        s->pc = (int *)((char *)p_ + ((((n_ + 3) & ~3) / 4) * sizeof(int) + (o) * sizeof(int)));                       \
    } while (0)

int *ScriptOp_FieldScene(Script *s)
{
    int *a;
    int *b;
    int *c;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (!(g_GameState.flags & 0x280000))
            Field_SetArea(*a);
        break;
    case 1:
        Field_Destroy();
        s->pc += 1;
        break;
    case 2:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Field_RequestArea(*a, *b);
        break;
    case 3: {
        int off = s->pc[1];
        FieldTrigger_SetLeaveScript((int)(s->base + off));
    }
        s->pc += 2;
        break;
    case 4: {
        int off = s->pc[1];
        FieldTrigger_SetZoneLeaveScript((int)(s->base + off));
    }
        s->pc += 2;
        break;
    case 5: {
        int *p;
        int n;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        p = s->pc;
        n = strlen(s->str) + 1;
        s->pc = p + ((n + 3) & ~3) / 4;
    } break;
    case 6:
        s->res2 = Field_IsActive() ? (s->res = FieldTrigger_GetCurrentId()) : (s->res = -1);
        s->pc += 1;
        break;
    case 7:
        if (Field_IsActive())
            AreaShape_LinkObjects();
        s->pc += 1;
        break;
    case 8: {
        Vec3A v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        BgField_UpdateCurrentVisibility(&v);
        s->pc += 4;
        break;
    }
    case 9:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Field_SetEnabled(*a != 0, 1);
        break;
    case 10:
        Field_CopyScript(s);
        s->pc += 1;
        break;
    case 11: {
        int off = s->pc[1];
        Field_SetPointTable(s->base + off);
    }
        s->pc += 2;
        break;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (Field_IsActive())
            FieldTrigger_SetScriptValue(*a);
        break;
    case 13:
        s->res2 = Field_IsActive() ? (s->res = FieldTrigger_GetScriptValue()) : (s->res = 0);
        s->pc += 1;
        break;
    case 14: {
        int off = s->pc[1];
        Field_SetPointNames(s->base + off);
    }
        s->pc += 2;
        break;
    case 15:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        BgField_SetCurrentShapeVisible(*a, s->pc, *b != 0);
        SKIPAT(0);
        break;
    case 16:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (Field_IsActive())
            BgField_SetCurrentModelFlags(*a, *b);
        break;
    case 17:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 18:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 19: {
        void *p1, *p2;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        p1 = DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), *a);
        p2 = DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), *b);
        if (p1 && p2) {
            r = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), p1, p2);
            s->res = r;
            s->res2 = r;
        }
        break;
    }
    case 20: {
        int off = s->pc[1];
        BgField_SetLightBox(s->base + off);
    }
        s->pc += 2;
        break;
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = BgField_GetCurrentModel(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 22: {
        int k = s->pc[1];
        int x = s->pc[2];
        float w = ((float *)s->pc)[3];
        int y = s->pc[4];
        int z = s->pc[5];
        s->pc += 6;
        Battle_StartFromField(Actor_FindByKind(0), Actor_FindByKind(k), x, 1, y, z, w);
        return 0;
    }
    case 25: {
        Actor *ac;
        Vec3A pos;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ac = Actor_FindByKind(*a);
        if (ac) {
            Actor_GetPos(ac, &pos);
            BgField_UpdateCurrentVisibility(&pos);
        }
        break;
    }
    case 26:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        FieldAsset_CreateProps(*a);
        break;
    case 27:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        FieldAsset_LoadProp((int)s->pc, *a, *b, *c);
        SKIPAT(0);
        break;
    case 28: {
        Field *f;
        s->res = 0;
        s->res2 = 0;
        f = Field_Get();
        if (f) {
            Script *sc = &f->sub[1];
            if (sc) {
                switch (sc->res) {
                case 0:
                    s->res = 1;
                    s->res2 = 1;
                    break;
                case 1:
                    s->res = 0;
                    s->res2 = 0;
                    break;
                case 2:
                    s->res = -1;
                    s->res2 = -1;
                    break;
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 29:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ScriptOp_FieldSceneStub(s->pc, *a, *b);
        SKIPAT(0);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        FieldModel_PlayAnim((int *)(void *)FieldAsset_GetProp(*a), *b, *c);
        break;
    case 31: {
        Pos *p = BgField_GetLight();
        if (p) {
            p->x = ((float *)s->pc)[1];
            p->y = ((float *)s->pc)[2];
            p->z = ((float *)s->pc)[3];
        }
        s->pc += 4;
        break;
    }
    case 32: {
        int *p = (int *)BgField_GetLight();
        if (p)
            p[12] = s->pc[1];
        s->pc += 2;
        break;
    }
    case 33: {
        int *p = (int *)BgField_GetLight();
        if (p)
            p[1] = s->pc[1];
        s->pc += 2;
        break;
    }
    case 34: {
        Pos *p = BgField_GetLight();
        if (p) {
            p->directionX = ((float *)s->pc)[1];
            p->directionY = ((float *)s->pc)[2];
            p->directionZ = ((float *)s->pc)[3];
        }
        s->pc += 4;
        break;
    }
    case 35: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        if (e) {
            for (i = 0; i < 2; i++) {
                if (e[i].flags & 1)
                    e[i].sub.Set0(*a != 0);
            }
        }
        break;
    }
    case 36: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (e[i].flags & 1)
                e[i].sub.Set1(*a != 0);
        }
        break;
    }
    case 37: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (e[i].flags & 1)
                e[i].sub.Set2(*a != 0);
        }
        break;
    }
    case 38: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = BgField_GetModels();
        for (i = 0; i < 2; i++) {
            if (e[i].flags & 1)
                e[i].sub.Set3(*a != 0);
        }
        break;
    }
    case 39: {
        void *l;
        Copy4 *d, *src;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        l = BgField_GetDesign();
        d = (Copy4 *)DesignData_FindMarkerByData((DesignData *)l, *a);
        if (d && (src = (Copy4 *)DesignData_FindStartMarker((DesignData *)l, *b)) != 0) {
            AreaShape *sh;
            *d = *src;
            sh = AreaShape_FindByShape(d);
            if (sh)
                sh->owner = 0;
        }
        break;
    }
    case 40:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 41:
        Field_ChangeArea(g_GameState.nextArea);
        s->pc += 1;
        break;
    case 42:
        Field_Unload();
        s->pc += 1;
        break;
    case 43:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        break;
    case 44:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Treasure_Open((int)s, *a);
        s->res = r;
        s->res2 = r;
        break;
    case 45: {
        int x = s->pc[1];
        float w = ((float *)s->pc)[2];
        int y = s->pc[3];
        int z = s->pc[4];
        int *name = s->pc + 5;
        Actor *p0;
        s->pc = name;
        p0 = Actor_FindByKind(0);
        Battle_StartFromField(p0, Actor_FindByName((const char *)name), x, 1, y, z, w);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        return 0;
    }
    case 46: {
        int i;
        if (BgField_GetMap()) {
            int n = DesignData_GetModelCount((DesignData *)(BgField_GetMap()->design));
            FieldModel **lst = BgField_GetMap()->items;
            int j;
            for (j = 0; j < n; j++) {
                if (lst[j] && ((int)lst[j]->models) && strcmp(lst[j]->name, (const char *)(s->pc + 7)) == 0) {
                    int *p = s->pc;
                    FieldModel_SetPaletteAnim(lst[j], p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                    break;
                }
            }
        }
        for (i = 0; i < FieldAsset_GetPropCount(); i++) {
            char *e = (char *)FieldAsset_GetProp(i);
            if (e && strcmp(e + 4, (const char *)(s->pc + 7)) == 0) {
                int *p = s->pc;
                FieldAsset_SetPropColor(i, p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                break;
            }
        }
        {
            int n_;
            s->pc = (int *)((char *)s->pc +
                            (((((n_ = strlen(s->str + 0x1C) + 1) + 3) & ~3) / 4) * sizeof(int) + 7 * sizeof(int)));
        }
        break;
    }
    case 47: {
        int i;
        for (i = 0; i < FieldAsset_GetPropCount(); i++) {
            char *e = (char *)FieldAsset_GetProp(i);
            if (e && strcmp(e + 4, (const char *)(s->pc + 2)) == 0)
                FieldAsset_SetPropLoop(i, s->pc[1]);
        }
        SKIPAT(2);
        break;
    }
    case 48: {
        int off = s->pc[1];
        ScreenFilter_Set((int)(s->base + off));
    }
        s->pc += 2;
        break;
    case 49: {
        Actor *ac = Actor_FindByKind(0);
        s->res = 0;
        s->res2 = 0;
        if (ac && g_GameState.pauseMode == 0 && (ac->action == ACTION_WALK || ac->action == ACTION_RUN)) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc += 1;
        break;
    }
    case 50:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 51:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 52: {
        int *p = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = p;
        BgField_StartCurrentPaletteAnim(*a, p + 5, p[0], p[1], p[2], p[3], ((float *)p)[4]);
        SKIPAT(5);
        break;
    }
    case 54: {
        float *fx, *fy;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, (int **)&fx);
        s->pc = Script_ReadOperand(s, s->pc, (int **)&fy);
        s->pc = Script_ReadOperand(s, s->pc, &b);
        {
            int i = *a;
            float x = *fx;
            float y = *fy;
            BgField_StartCurrentModelFade(i, *b, x, y);
        }
        break;
    }
    case 55:
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 57:
        s->pc += 2;
        break;
    case 58: {
        int *p;
        int n;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (ObjFile_FindDataByName((const char *)s->pc, 0, 0) || (g_GameState.flags & GAME_DUNGEON))
            TexBank_Load((char *)s->pc, *a, 0);
        p = s->pc;
        n = strlen(s->str) + 1;
        s->pc = p + ((n + 3) & ~3) / 4;
    } break;
    case 59: {
        int *p = s->pc;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 60:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Field_LoadTexture(*a, s->pc);
        s->res = r;
        s->res2 = r;
        SKIPAT(0);
        break;
    case 61:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 62:
        s->pc += 1;
        break;
    case 63: {
        int *p = s->pc;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 64:
        s->pc += 1;
        break;
    case 65:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = Treasure_OpenByGroup(s, *a);
        s->res = r;
        s->res2 = r;
        break;
    case 80: {
        int off = s->pc[1];
        Dialog_Open((int)(s->base + off), 1, 2);
    }
        s->pc += 2;
        break;
    case 81:
        if (!Dialog_StopScript()) {
            g_GameState.flags &= ~GAME_SCREEN_OPEN;
            s->pc += 1;
        }
        return 0;
    case 82:
        r = Dialog_GetYesNoResult();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 83: {
        int off = s->pc[1];
        Dialog_OpenMode3((int)(s->base + off));
    }
        s->pc += 2;
        break;
    case 84: {
        int off = s->pc[1];
        Field_SetScriptTable(s->base + off);
    }
        s->pc += 2;
        break;
    case 85:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 86:
        Save_FillMasterMp();
        Save_FillServantHpMp();
        s->pc += 1;
        break;
    case 87: {
        Actor *a1, *a2;
        int v;
        int *name = s->pc + 1;
        a1 = Actor_FindByName((const char *)name);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        name = s->pc;
        a2 = Actor_FindByName((const char *)name);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        v = s->pc[1];
        s->pc += 1;
        Battle_StartFromField(a1, a2, 0, 1, 3, v, 0.0f);
        return 0;
    }
    case 88:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->res2 = Treasure_GiveItem(*a, *b, *c);
        break;
    case 89:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int off = *a;
            Dialog_OpenItem((int)(s->base + off), 1, 2);
        }
        break;
    case 90:
        FieldStatus_Add(-1, 0x70, 0, 0);
        FieldStatus_Remove(0x6E);
        s->pc += 1;
        break;
    case 91: {
        Actor *ac = Actor_FindByKind(Field_GetEnemyKind());
        s->res = 0;
        s->res2 = 0;
        if (ac) {
            if (strcmp(ac->name, (const char *)(s->pc + 1)) == 0) {
                s->res = 1;
                s->res2 = 1;
            }
        }
        int n;
        s->pc = (int *)((char *)s->pc + (((((n = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 92:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc += 1;
        break;
    case 93:
        Field_Exit();
        break;
    case 94: {
        int off = s->pc[1];
        Dialog_OpenMode5((int)(s->base + off), 0);
    }
        s->pc += 2;
        break;
    case 95: {
        int o1 = s->pc[1];
        Dialog_OpenMode5((int)(s->base + o1), (int)(s->base + s->pc[2]));
    }
        s->pc += 3;
        break;
    case 96: {
        int off = s->pc[1];
        Dialog_OpenMode1((int)(s->base + off), 1);
    }
        s->pc += 2;
        break;
    case 97: {
        int o1 = s->pc[1];
        Dialog_OpenMode2((int)(s->base + o1), (int)(s->base + s->pc[2]), 1);
    }
        s->pc += 3;
        break;
    case 98: {
        int off = s->pc[1];
        Dialog_OpenMode4((int)(s->base + off));
    }
        s->pc += 2;
        break;
    case 99: {
        int off = s->pc[1];
        Dialog_OpenMode6((int)(s->base + off), 0);
    }
        s->pc += 2;
        break;
    case 100: {
        int o1 = s->pc[1];
        Dialog_OpenMode6((int)(s->base + o1), (int)(s->base + s->pc[2]));
    }
        s->pc += 3;
        break;
    }
    return s->pc;
}

int *ScriptOp_1B(Script *s)
{
    int *a;
    int *b;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 10:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        AreaShape_DeleteById(*a);
        break;
    case 11: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = AreaShape_RemoveGroup((void *)*a, *b);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 12:
        AreaShape_DeleteByFieldObj(((int)g_ScriptContext.object));
        s->pc++;
        break;
    case 13:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        AreaShape_SetActive(*a, *b);
        break;
    }
    return s->pc;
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

inline void GetNodeR(Actor *t, int k, Vec3WA &o, float a, float b, float c)
{
    Actor_ResolvePosition(t, k, &o, a, b, c);
}

inline float Arg(Script *s, int k)
{
    return ((float *)s->pc)[k];
}

int *ScriptOp_Proc(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    float *fb;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        Chara_InitCommon();
        s->pc += 1;
        break;
    case 1:
        Proc_UpdateInput();
        s->pc += 1;
        break;
    case 2:
        Proc_UpdateAnimations();
        s->pc += 1;
        break;
    case 3:
        Proc_UpdatePositions();
        s->pc += 1;
        break;
    case 4:
        Proc_UpdateCollisions();
        s->pc += 1;
        break;
    case 5:
        Proc_Render3D();
        s->pc += 1;
        break;
    case 6:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        Chara_LoadModel((int)((void *)*a), (int)((void *)*b), *c, -1, -1, 1, 0, 1, 0, -1, 1, 0, 0, 0, 0);
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            Chara_SetHp(PL, *a);
        break;
    case 8:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            Chara_SetMp(PL, *a);
        break;
    case 9:
        s->res2 = PL ? (s->res = Chara_GetHp(PL)) : (s->res = 0);
        s->pc += 1;
        break;
    case 10:
        s->res2 = PL ? (s->res = Chara_GetMp(PL)) : (s->res = 0);
        s->pc += 1;
        break;
    case 11:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->action = *a;
            PL->currentAction = ACTION_NONE;
            PL->flags |= 0x100000;
        }
        return 0;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->primaryAction = *a;
            PL->flags |= 2;
        }
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->secondaryAction = *a;
            PL->flags |= 0x200;
        }
        break;
    case 14:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->options & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 15:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->partner) {
            r = PL->partner->options & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 16:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->serial = GameState_NextSerial();
            PL->f80 = *a;
        }
        break;
    case 17:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL)
            Actor_StartOverlay(PL, *c, *a, -1, *b);
        break;
    case 18: {
        if (PL)
            Actor_SetSpeedFixed(PL, Actor_GetFieldSpeed(PL));
        s->pc += 1;
        break;
    }
    case 19:
        s->res2 = PL ? (s->res = Item_GetScriptIndex(PL->usedItemCategory, PL->usedItemId)) : (s->res = 0);
        s->pc += 1;
        break;
    case 20:
        if (PL)
            Actor_Reappear(PL);
        s->pc += 1;
        break;
    case 21:
        if (PL) {
            PL->stateFlags |= 0x10000;
            Actor_StartFade(PL, 1, 0xFFFFFF, 0x10);
            PL->reappearDelay = 0x96;
        }
        s->pc += 1;
        break;
    case 22:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->safeTime) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc += 1;
        break;
    case 23:
        s->res = 0;
        s->res2 = 0;
        if (PL) {
            r = EnemyId_GetRank(PL->charaId, PL->id);
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 24:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL && PL->partner)
            Actor_StartOverlay(PL->partner, *c, *a, -1, *b);
        break;
    case 25:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            Actor_PlayActionSe(PL, *a);
        break;
    case 26:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        if (PL)
            Actor_StartTint(PL, *a, *b, *c, *d);
        break;
    case 27:
        if (PL)
            Player_UseItem(PL->usedItemCategory, PL->usedItemId);
        s->pc += 1;
        break;
    case 28:
        if (PL)
            Player_UseSkill((void *)PL->usedSkill, PL->skillCost);
        s->pc += 1;
        break;
    case 29:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->stateFlags & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 50:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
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
        s->pc += 1;
        break;
    case 52:
        s->res2 = PL ? (s->res = PL->motionSet->flags & 2) : (s->res = 0);
        s->pc += 1;
        break;
    case 53: {
        Actor *o;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL && (o = Actor_FindByLeader(PL)) != 0) {
            o->secondaryAction = *a;
            o->flags |= 0x200;
        }
        break;
    }
    case 54:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, (int **)&fb);
        s->res = 0;
        s->res2 = 0;
        if (PL) {
            switch (*a) {
            case 0: {
                float f = Actor_GetStickTurn(PL, 0) * 57.29578f;
                Actor *p = PL;
                Actor_TurnToDeg(p, f + Actor_GetYaw((Actor *)p) * 57.29578f, *fb);
                s->res = 1;
                s->res2 = 1;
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
                    float ang = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, ang);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 2: {
                if (PL->targetActor) {
                    Vec3WA q;
                    Actor_GetPos(PL->targetActor, &q);
                    Actor_TurnTowardPosition(PL, &q, *fb);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 3: {
                Actor *o = PL->leader;
                if (o && o->nearestTarget) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(o->nearestTarget, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float ang = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, ang);
                    s->res = 1;
                    s->res2 = 1;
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
                    float ang = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, ang);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 5: {
                if (PL->partner) {
                    Vec3WA q;
                    Actor_GetPos(PL->partner, &q);
                    Actor_TurnTowardPosition(PL, &q, *fb);
                    s->res = 1;
                    s->res2 = 1;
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
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            Actor_SetHands(PL, *a, *b, 0);
        break;
    case 57: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        float *pf = (float *)s->pc;
        if (PL) {
            Vec3WA o;
            Actor_ResolvePosition(PL, *a, &o, pf[0], pf[1], pf[2]);
            Actor_SetPosVec(PL, &o);
            pf = (float *)s->pc;
        }
        s->pc = (int *)(pf + 3);
        break;
    }
    case 58: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        float *pf = (float *)s->pc;
        if (PL) {
            float ang = Actor_ResolveTurnAngle(PL, *a, *pf * 0.017453292f);
            Actor_SetRotY(PL, ang);
            pf = (float *)s->pc;
        }
        s->pc = (int *)(pf + 1);
        break;
    }
    case 59:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            if (PL->motionMode == -1)
                Actor_PlayMotion(PL, *a, *b, 0.0f);
            else
                Actor_PlayMotion(PL, *a, PL->motionMode, 0.0f);
        }
        break;
    case 60:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 61:
        s->res2 = PL ? (s->res = PL->buttons[0]) : (s->res = 0);
        s->pc += 1;
        break;
    case 62:
        s->res2 = PL ? (s->res = PL->buttons[2]) : (s->res = 0);
        s->pc += 1;
        break;
    case 63:
        s->res2 = PL ? (s->res = PL->buttons[3]) : (s->res = 0);
        s->pc += 1;
        break;
    case 64:
        s->res2 = PL ? (s->res = PL->buttons[1]) : (s->res = 0);
        s->pc += 1;
        break;
    case 65:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons[0];
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 66:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons[2];
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 67:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons[3];
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 68:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader)
            s->res2 = s->res = PL->leader->buttons[1];
        s->pc += 1;
        break;
    case 69:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        {
            Actor *p = PL;
            Model *q = &p->model;
            if (p) {
                float f = q->frame;
                Actor_PlayMotion(p, *a, *b, f);
            }
        }
        break;
    case 70:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            Actor_ShowWeapon(PL, *a, *b);
        break;
    case 71: {
        if (PL)
            Actor_PlayMotion(PL, -1, SkillData_Get18(PL->usedSkill), 0.0f);
        s->pc += 1;
        break;
    }
    case 72:
        s->res2 = PL ? (s->res = PL->usedSkill) : (s->res = 0);
        s->pc += 1;
        break;
    case 73:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 74:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            PL->firstLock = *a;
        break;
    case 75:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 76:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            PL->secondLock = *a;
        break;
    case 77:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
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
                Vec3WA pf;
                Vec3WA pe;
                Actor_GetPos(PL, &pa);
                GetNodeR(PL->partner, 3, pb, Arg(s, 1), 0.0f, 0.0f);
                pa.y += 0.5f;
                pb.y += 0.5f;
                r = CollisionGroup_RayCast(
                    (CollisionGroup *)BgField_GetCollisionList(pa.y), &pa, &pb, 2, (Vec4A *)&pe, &pf, 0);
                s->res = r;
                s->res2 = r;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 2;
        break;
    case 100:
        r = 0;
        if (PL) {
            r = s->res = Actor_StartAutoBattle(PL);
        }
        s->res2 = r;
        s->pc += 1;
        break;
    case 101:
        if (PL) {
            FieldObj *h = FieldObj_FindNearest(&PL->position, 0x1000, 0x10020, 0);
            if (h) {
                r = AreaShape_RemoveGroup((*(void **)&h->id), 1);
                s->res = r;
                s->res2 = r;
                if (r) {
                    PL->treasureCount++;
                    PL->aiEvents |= 8;
                }
            }
        }
        s->pc += 1;
        break;
    case 102:
        if (PL) {
            Actor_RunAiScript(PL, (int *)PL->floorScript, 0);
            Actor_TickCooldown(PL);
        }
        s->pc += 1;
        break;
    case 103:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            Actor *t;
            int k;
            int id;
            if (*a) {
                if (!PL->partner)
                    break;
                k = *b;
                t = PL->partner;
            } else {
                k = *b;
                t = PL;
            }
            id = 0;
            switch (k) {
            case 0:
                id = t->fieldEffectId;
                break;
            case 1:
                id = t->fieldEffectGroup;
                break;
            }
            if (id != -1) {
                Vec3WA v = t->position;
                v.y += 0.35f;
                DungeonDamage_Show(&v, id, -1, 0, *b);
            }
        }
        break;
    case 104: {
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->nearestTarget) {
            if (Actor_CompareLevel(PL, PL->nearestTarget) == 2) {
                s->res = 1;
                s->res2 = 1;
            }
        }
        s->pc += 1;
        break;
    }
    case 105: {
        int v = s->pc[1];
        if (PL)
            SetMotionPaused(PL, v != 0);
    }
        s->pc += 2;
        break;
    case 106:
        if (PL) {
            Actor *p = PL;
            if (p->fx == 0) {
                int id = -1;
                id = PickId(CharaId_GetBase(p->id));
                if (id != -1)
                    p->fx = FieldEffect_Attach(p, id, 0x385, 3, -1.0f);
            }
        }
        s->pc += 1;
        break;
    case 107:
        if (PL)
            PL->speedScale = PL->baseSpeedScale;
        s->pc += 1;
        break;
    case 108:
        if (PL)
            PL->speedScale = 1.0f;
        s->pc += 1;
        break;
    case 109:
        Chara_SetTaskEnabled(s->pc[1] != 0);
        s->pc += 2;
        break;
    }
    return s->pc;
}

struct EventGameCameraView : GameCamera {
    void Set561(bool v) { camAnimLoop = v; }
};

typedef struct Obj {
    char p[0x20];
    Vec3A pos;
} Obj;

typedef struct Anim {
    char p[0x14];
    int eventPak;
} Anim;

typedef struct Item {
    char p[0x20];
    unsigned int assetFlags;
} Item;

typedef struct List {
    DListNode head;
    char rest[0x1C10 - 0xC];
} List;

typedef struct ActorMgr {
    char p[0x91C];
    List lists[4];
} ActorMgr;

extern "C" {
extern ActorMgr g_ActorMgr;
}

#define SKIP_STR1()                                                                                                    \
    do {                                                                                                               \
        int n_;                                                                                                        \
        s->pc =                                                                                                        \
            (int *)((char *)s->pc + (((((n_ = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));   \
    } while (0)

int *ScriptOp_Event(Script *s)
{
    int *e;
    int *pc;
    int v;
    int id;
    int *name;
    char buf[256];
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        Event_Setup(s->pc[1]);
        s->pc += 2;
        break;
    case 1:
        if (Event_Get())
            return 0;
        s->pc += 1;
        break;
    case 2:
        e = (int *)Event_Get();
        if (e) {
            Event_LoadPak((Event *)e, s->pc + 1);
            Event_SetActive(1);
        }
        {
            int n;
            s->pc =
                (int *)((char *)s->pc + (((((n = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        break;
    case 3:
        e = (int *)Event_Get();
        if (!e)
            break;
        switch (*e) {
        case 1:
        case 2:
            return 0;
        case 4:
            s->pc += 1;
            break;
        }
        break;
    case 4:
        e = (int *)Event_Get();
        if (e)
            Event_PlayModels((Event *)e);
        s->pc += 1;
        break;
    case 5:
        e = (int *)Event_Get();
        if (e) {
            if (!Event_AreModelsDone((Event *)e))
                return 0;
        }
        s->pc += 1;
        break;
    case 6:
        e = (int *)Event_Get();
        if (e)
            Event_ReleaseModels((Event *)e);
        s->pc += 1;
        break;
    case 7: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_PlayCamera((Event *)e, v);
        s->pc += 3;
        break;
    }
    case 8: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a) {
            memset(buf, 0, 0xFF);
            if (a->variant >= 0)
                sprintf(buf, D_08A1F270, Chara_GetSlot(a->id), a->variant);
            else
                sprintf(buf, D_08A1F284, Chara_GetSlot(a->id));
            CharaData_Find(a->id);
            {
                int h = (int)MotionPak_Load(buf, 0);
                MotionSet_SetPak(((MotionSet *)a->motionSet), 5, h);
            }
        }
        SKIP_STR1();
        break;
    }
    case 9: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a) {
            int x = ((Anim *)((MotionSet *)a->motionSet)->paks)->eventPak;
            if (x) {
                MotionPak_Release((MotionPak *)x);
                ((Anim *)((MotionSet *)a->motionSet)->paks)->eventPak = 0;
            }
        }
        SKIP_STR1();
        break;
    }
    case 10: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_ShowPicture((Event *)e, v);
        s->pc += 3;
        break;
    }
    case 11: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_HidePicture((Event *)e, v);
        s->pc += 3;
        break;
    }
    case 12: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a)
            Portrait_LoadEvent(a->id, 0, a->variant);
        SKIP_STR1();
        break;
    }
    case 13: {
        Actor *a = Actor_FindByName((const char *)(s->pc + 1));
        if (a)
            Portrait_FreeEvent(a->id);
        SKIP_STR1();
        break;
    }
    case 14:
        Event_Get();
        s->pc += 1;
        break;
    case 15: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_FormatPakName((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 16: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestCharaPak((Event *)e, v, 0, -1, 0);
        s->pc += 2;
        break;
    }
    case 17: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestSakuraPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 18: {
        int v = s->pc[1];
        s->pc += 2;
        Actor *a = Actor_FindByName((const char *)s->pc);
        e = (int *)Event_Get();
        if (e) {
            if (a) {
                Vec3A pos;
                Vec3A dir;
                Vec3A fwd;
                Actor_GetPos(a, &pos);
                {
                    Obj *o = ((Obj *)&a->model.matrix);
                    float x = o->pos.x;
                    float y = o->pos.y;
                    float z = o->pos.z;
                    dir.x = x;
                    dir.y = y;
                    dir.z = z;
                }
                fwd.x = 0.0f;
                fwd.y = 0.0f;
                fwd.z = 1.0f;
                Event_PlayCameraAt((Event *)e, v, (Vec3W *)&pos, Vec3_YawDiff(&fwd, &dir));
            }
        }
        SKIP_STR1();
        break;
    }
    case 19: {
        int *p = s->pc;
        int x = p[1];
        int y = p[2];
        int z = p[3];
        g_GameState.screenParams[7] = x;
        g_GameState.screenParams[8] = y;
        g_GameState.screenParams[9] = z;
    }
        s->pc += 4;
        break;
    case 20: {
        int *p = s->pc;
        int x = p[1];
        float y = ((float *)p)[2];
        int z = p[3];
        g_GameState.screenParams[4] = x;
        g_GameState.screenParams[5] = (int)y;
        g_GameState.screenParams[6] = z;
    }
        s->pc += 4;
        break;
    case 21: {
        int *p = s->pc;
        int x = p[1];
        int y = p[2];
        int z = p[3];
        int w = p[4];
        g_GameState.screenParams[0] = x;
        g_GameState.screenParams[1] = y;
        g_GameState.screenParams[2] = z;
        g_GameState.screenParams[3] = w;
    }
        s->pc += 5;
        break;
    case 22:
        e = (int *)Event_Get();
        if (e)
            Event_DisableActors((Event *)e);
        s->pc += 1;
        break;
    case 23: {
        name = s->pc + 1;
        int n;
        s->pc += (((n = strlen((const char *)name) + 1) + 3) & ~3) / 4;
        int v = s->pc[1];
        id = Chara_FindIdByName((const char *)name);
        e = (int *)Event_Get();
        if (e)
            Event_AddActor((Event *)e, id, v);
        s->pc += 2;
        break;
    }
    case 24:
        ActorMgr_ClearEventMotions();
        s->pc += 1;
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
                Effect *m;
                if (j >= FieldEffect_CountById(ids[i]))
                    break;
                m = (Effect *)FieldEffect_GetById(ids[i], j);
                if (m)
                    m->flags = (m->flags & ~0x400) | (on << 10);
            }
        }
        s->pc += 1;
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
                Effect *m;
                if (j >= FieldEffect_CountById(ids[i]))
                    break;
                m = (Effect *)FieldEffect_GetById(ids[i], j);
                if (m)
                    m->flags = (m->flags & ~0x400) | (on << 10);
            }
        }
        s->pc += 1;
        break;
    }
    case 27: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestServantExPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 28:
        e = (int *)Event_Get();
        if (!e)
            break;
        switch (*e) {
        case 1:
        case 2:
            return 0;
        case 4:
            s->pc += 1;
            break;
        }
        break;
    case 29: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_ReloadServant((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 30: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_ReloadServantEx((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 31:
        e = (int *)Event_Get();
        if (e) {
            if (!Event_LoadMapTextures(e))
                return 0;
            s->pc += 1;
        } else {
            s->pc += 1;
        }
        break;
    case 32: {
        v = s->pc[2];
        e = (int *)Event_Get();
        if (e)
            Event_SetPictureNegatePriority(e, v);
        s->pc += 3;
        break;
    }
    case 33: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestPlayerPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 34: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e)
            Event_RequestServantPak((Event *)e, v);
        s->pc += 2;
        break;
    }
    case 35:
        e = (int *)Event_Get();
        if (e)
            Event_SetKeepActorsVisible((Event *)e, 1);
        s->pc += 1;
        break;
    case 36: {
        v = s->pc[1];
        if (Event_Get())
            ((EventGameCameraView *)g_Camera)->Set561(v != 0);
        s->pc += 2;
        break;
    }
    case 37: {
        v = s->pc[1];
        e = (int *)Event_Get();
        if (e) {
            if (v == 0)
                Event_ShowActors(e);
            else
                Event_HideActors((int)e);
        }
        s->pc += 2;
        break;
    }
    case 38:
        e = (int *)Event_Get();
        if (e)
            Event_SetReplaceNextPak((Event *)e);
        s->pc += 1;
        break;
    case 39: {
        int i;
        for (i = 0; i < 4; i++) {
            DListNode *h = &g_ActorMgr.lists[i].head;
            DListNode *n;
            for (n = h->next; n != h; n = n->next) {
                if (n->data)
                    ((Item *)n->data)->assetFlags |= 8;
            }
        }
        s->pc += 1;
        break;
    }
    }
    return s->pc;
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
