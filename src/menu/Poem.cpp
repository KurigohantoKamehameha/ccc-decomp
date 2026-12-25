#include "game/poem.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/file_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/poem_base_globals.h"
#include "game/poem_funcs.h"
#include "game/poem_global_funcs.h"
#include "game/poem_globals.h"
#include "game/poem_task.h"
#include "game/poem_task_globals.h"
#include "game/poem_task_state_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern char D_08A2E4B0[];
extern char D_089BD55C[];
extern char D_08A2E530[];
extern char D_089BD57C[];
extern char D_08A2E5B0[];
extern char D_089BD58C[];
int __record_needed_destruction(int *, int *);
extern int D_08A2962C;
extern ScreenStateFunc D_089BD664;
}

struct T;

void Poem_Start(int a)
{
    if (!g_PoemCurrent && a >= 0 && a < 9) {
        T *r = 0;
        T *p = (T *)Mem_New(0x170);
        if (p) {
            Poem_Ctor((int)p, a);
            r = p;
        }
        g_PoemCurrent = (Poem *)r;
    }
}

void Poem_Detach(void)
{
    if (!(g_PoemCurrent == 0)) {
        g_PoemCurrent->done = 0x1;
    }
    g_PoemCurrent = 0;
    return;
}

int Poem_IsOpen(void)
{
    return g_PoemCurrent != 0;
}

int Poem_Ctor(int param_1, unsigned int param_2)

{
    int iVar1;
    unsigned int uVar2;

    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Poem_vtable;
    *(unsigned char **)(param_1 + 0x48) = (unsigned char *)&Poem_ifaceVtable;
    Layout_Init((Layout *)(param_1 + 0x50));
    Layout_Init((Layout *)(param_1 + 0xb0));
    FadeRect_Ctor((FadeRect *)(param_1 + 0x110), 0xff000000, 1, 0, 0);
    *(unsigned int *)(param_1 + 0x140) = 0;
    *(unsigned int *)(param_1 + 0x144) = param_2;
    *(unsigned int *)(param_1 + 0x150) = 0;
    *(unsigned int *)(param_1 + 0x158) = 0;
    *(unsigned int *)(param_1 + 0x15c) = 0;
    *(unsigned int *)(param_1 + 0x160) = 0;
    *(unsigned int *)(param_1 + 0x164) = 0xffffffff;
    *(unsigned char *)(param_1 + 0x168) = 0;
    *(unsigned char *)(param_1 + 0x169) = 0;
    Event_SetCurrentBusy();
    uVar2 = 0;
    iVar1 = param_1;
    do {
        *(unsigned int *)(iVar1 + 0x148) = 0;
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 4;
    } while (uVar2 < 2);
    Poem_LoadAssets((Poem *)param_1);
    return param_1;
}

typedef struct Iface {
    void *vt;
} Iface;

inline void Iface_Dtor(Iface *i)
{
    if (i)
        i->vt = D_08A2D498;
}

typedef struct S {
    char p0[0x44];
    void *vt;
    Iface i;
    int pad4C;
    Layout m50;
    Layout mB0;
    char m110[4];
} S;

void Poem_Dtor(void *s, unsigned int flags)
{
    if ((S *)s) {
        ((S *)s)->vt = Poem_vtable;
        ((S *)s)->i.vt = Poem_ifaceVtable;
        Poem_Unload((S *)s);
        g_PoemCurrent = 0;
        Event_ClearCurrentBusy();
        FadeRect_Dtor(((S *)s)->m110, 2);
        Layout_Delete((Layout *)(int)(&((S *)s)->mB0), 2);
        Layout_Delete((Layout *)(int)(&((S *)s)->m50), 2);
        Iface_Dtor(&((S *)s)->i);
        Task_Dtor((Task *)((S *)s), 0);
        if (flags & 1)
            Mem_Free((S *)s);
    }
}

void Poem_Unload(void *arg0)
{
    int var_s1;
    unsigned char temp_a0;
    void *var_s0;

    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0xB0));
    Layout_Release((Layout *)(void *)((signed char *)arg0 + 0x50));
    TexBank_Free(Poem_GetTextId((Poem *)arg0));
    ResTable_Remove(0x419);
    ResTable_Remove(0x418);
    LayoutRes_Unload(0x40F);
    LayoutRes_Unload(0x40E);
    temp_a0 = (*(unsigned char *)((char *)arg0 + 0x169));
    var_s1 = 1;
    if (temp_a0 != 0) {
        EffectSystem_Close();
        var_s1 = 1;
    }
    var_s0 = ((void *)((signed char *)arg0 + 4));
    do {
        EffectSystem_RemovePack((*(int *)((char *)var_s0 + 0x148)));
        File_Free((void *)(*(int *)((char *)var_s0 + 0x148)));
        (*(int *)((char *)var_s0 + 0x148)) = 0;
        var_s1 -= 1;
        var_s0 = (void *)((signed char *)var_s0 - 4);
    } while (var_s1 >= 0);
    Sound_FreeBank((Sound *)g_Sound, 0xB);
}

void Poem_Draw(int p0)
{
    FadeRect_Draw((FadeRect *)(p0 + 272));
    Layout_Draw((Layout *)(p0 + 80));
    Layout_Draw((Layout *)(p0 + 176));
}

struct O {
    char p[0xB0];
    char poem[0x60];
};

void Poem_GetPartPos(Vec2W *out, void *oArg, int name)
{
    O *o = (O *)oArg;
    struct Vec2W q;
    Layout *l;
    q.x = 0.0f;
    q.y = 0.0f;
    l = (Layout *)o->poem;
    Layout_GetPartPos(l, Layout_FindPart(l, (const char *)name), (Vec2 *)&q);
    *out = q;
}

void Poem_GetLightPos(Vec2W *out, int a)
{
    struct Vec2W q;
    Poem_GetPartPos(&q, (void *)a, (int)D_089BD554);
    *out = q;
}

void *Poem_MakeDatPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&D_08A2E4B0), 0, 0x80);
    sprintf((char *)(&D_08A2E4B0), (const char *)(&D_089BD55C), (&D_089BD56C), p0->kind);
    return (&D_08A2E4B0);
}

void *Poem_MakeMobPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&D_08A2E530), 0, 0x80);
    sprintf((char *)(&D_08A2E530), (const char *)(&D_089BD57C), (&D_089BD56C), p0->kind);
    return (&D_08A2E530);
}

void *Poem_MakeTxbPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&D_08A2E5B0), 0, 0x80);
    sprintf((char *)(&D_08A2E5B0), (const char *)(&D_089BD58C), (&D_089BD56C), p0->kind);
    return (&D_08A2E5B0);
}

int Poem_GetTextId(Poem *poem)
{
    int temp_a0;

    temp_a0 = (*(int *)((char *)poem + 0x144));
    if ((temp_a0 >= 0) && (temp_a0 < 9)) {
        return temp_a0 + 0x186;
    }
    return -1;
}

void Poem_Close(void)
{
    if (g_Poem) {
        g_Poem->done = 1;
        g_Poem = 0;
    }
}

int Poem_IsDone(void)
{
    return (*(unsigned int *)&g_Poem) < 1;
}

void Poem_InitGlobal(void)
{
    *((int *)(((signed char *)(&g_PoemPos)) + 4)) = (*((int *)(((signed char *)(&g_PoemPos)) + 0)) = 0);
    __record_needed_destruction(&D_08A2962C, (int *)&g_PoemPos);
}

void PoemGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *PoemTaskState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089BD664;
    screenState->previous = D_089BD664;
    screenState->phase = 0;
    return screenState;
}

void PoemTaskState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
