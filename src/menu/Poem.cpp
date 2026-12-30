#include "game/poem.h"
#include "game/asset_buffer.h"
#include "game/effect.h"
#include "game/effect_globals.h"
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
#include "game/poem_task_funcs.h"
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
extern char g_PoemDatPath[];
extern char g_PoemMobPath[];
extern char g_PoemTxbPath[];
int __record_needed_destruction(int *, int *);
extern int g_PoemGlobalDtorNode;
extern char EffectFollow_Init[];
extern char EffectFollow_Update[];
extern ScreenStateFunc PoemTask_NoState_method;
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

inline void DestroyLightSource(PoemLightSource *lightSource)
{
    if (lightSource)
        lightSource->vtable = D_08A2D498;
}

void Poem_Dtor(void *s, unsigned int flags)
{
    if ((Poem *)s) {
        ((Poem *)s)->vtable = Poem_vtable;
        ((Poem *)s)->lightSource.vtable = Poem_ifaceVtable;
        Poem_Unload((Poem *)s);
        g_PoemCurrent = 0;
        Event_ClearCurrentBusy();
        FadeRect_Dtor(((Poem *)s)->fade, 2);
        Layout_Delete((Layout *)(int)(&((Poem *)s)->poem), 2);
        Layout_Delete((Layout *)(int)(&((Poem *)s)->title), 2);
        DestroyLightSource(&((Poem *)s)->lightSource);
        Task_Dtor((Task *)((Poem *)s), 0);
        if (flags & 1)
            Mem_Free((Poem *)s);
    }
}

void Poem_Unload(Poem *poem)
{
    Layout_Release(&poem->poem);
    Layout_Release(&poem->title);
    TexBank_Free(Poem_GetTextId(poem));
    ResTable_Remove(0x419);
    ResTable_Remove(0x418);
    LayoutRes_Unload(0x40F);
    LayoutRes_Unload(0x40E);
    if (poem->ownsEffects)
        EffectSystem_Close();
    for (int i = 1; i >= 0; i--) {
        EffectSystem_RemovePack((int)poem->effectPacks[i]);
        File_Free(poem->effectPacks[i]);
        poem->effectPacks[i] = 0;
    }
    Sound_FreeBank(g_Sound, 0xB);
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
    Layout *layout;
    q.x = 0.0f;
    q.y = 0.0f;
    layout = (Layout *)o->poem;
    Layout_GetPartPos(layout, Layout_FindPart(layout, (const char *)name), (Vec2 *)&q);
    *out = q;
}

void Poem_GetLightPos(Vec2W *out, int a)
{
    struct Vec2W q;
    Poem_GetPartPos(&q, (void *)a, (int)"light");
    *out = q;
}

void Poem_UpdateLight(Poem *poem)
{
    if (Layout_GetFrame(&poem->poem) % 5 == 0) {
        LayoutColor r;
        Effect *effect;
        r = Layout_GetPartColorNamed(&poem->poem, "light");
        if (r.a && (effect = EffectSystem_Create(0x2032230, 1))) {
            effect->flags |= 0x4000;
            effect->updateCallback = EffectFollow_Update;
            effect->updateArg = poem;
            effect->drawCallback = EffectFollow_Init;
            effect->drawArg = (int)poem;
            effect->callbackFlags |= g_EffectCallbackAfterFlag;
        }
    }
}

void *Poem_MakeDatPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&g_PoemDatPath), 0, 0x80);
    sprintf((char *)(&g_PoemDatPath), (const char *)("%spoem_%02d.dat"), ("interface/poem/"), p0->kind);
    return (&g_PoemDatPath);
}

void *Poem_MakeMobPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&g_PoemMobPath), 0, 0x80);
    sprintf((char *)(&g_PoemMobPath), (const char *)("%spoem_%02d.mob"), ("interface/poem/"), p0->kind);
    return (&g_PoemMobPath);
}

void *Poem_MakeTxbPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&g_PoemTxbPath), 0, 0x80);
    sprintf((char *)(&g_PoemTxbPath), (const char *)("%scpt_%02d.txb"), ("interface/poem/"), p0->kind);
    return (&g_PoemTxbPath);
}

int Poem_GetTextId(Poem *poem)
{
    int index = poem->kind;
    if (index >= 0 && index < 9)
        return index + 0x186;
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

void Poem_LoadAssets2(PoemTask *poemTask)
{
    if (poemTask->step == 0) {
        g_PoemPos.data = 0;
        g_PoemPos.size = 0;
        if (!LayoutRes_Load("interface/poem/poem_ex.dat", 0x410, (int)1) ||
            !ResTable_Add("interface/poem/poem_ex.mob", 0x41A) ||
            !TexBank_Load("interface/poem/poem_ex_tex.txb", 399, 0)) {
            PoemTask_SetState((ScreenState *)poemTask->state, PoemTask_Unload_method, 0);
        } else {
            poemTask->effectPack = (int)File_Load("effect/field/ef200050.efc", 0, 0, -1, 0, 0);
            EffectSystem_AddPack((int)poemTask->effectPack, 1, 0);
            if (!EffectSystem_IsOpen()) {
                EffectSystem_Open();
                poemTask->ownsEffects = 1;
            }
            PoemTask_SetState((ScreenState *)poemTask->state, PoemTask_UpdateOpen_method, 0);
        }
    }
}

void Poem_InitGlobal(void)
{
    g_PoemPos.data = 0;
    g_PoemPos.size = 0;
    __record_needed_destruction(&g_PoemGlobalDtorNode, (int *)&g_PoemPos);
}

extern "C" void PoemBase_Dtor(void *base, int flags)
{
    PoemLightSource *lightSource = (PoemLightSource *)base;
    if (lightSource) {
        lightSource->vtable = D_08A2D498;
        if (flags & 1)
            Mem_Free(lightSource);
    }
}

void PoemGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *PoemTaskState_Ctor(ScreenState *screenState)
{
    screenState->current = PoemTask_NoState_method;
    screenState->previous = PoemTask_NoState_method;
    screenState->phase = 0;
    return screenState;
}

void PoemTaskState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
