#include "game/mob.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/advice_global_funcs.h"
#include "game/advice_globals.h"
#include "game/advice_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/state_of.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char g_AdviceGlobalDtorNode[];
extern int __record_needed_destruction(void *);
extern char s_interface_advice_0000_txb[1], s_interface_advice_adv_all_dat[1], s_interface_advice_0000_mob[1];
extern const ScreenStateFunc Advice_UpdateMotion_method, Bbc_Unload_method, Bbc_LoadAssets_method, Advice_Finish_method;
}

void Advice_LoadAssets(Advice *advice)
{
    float pos[4];
    int mode;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0.0f;
    TexBank_Load(s_interface_advice_0000_txb, 0x10A, 0);
    LayoutRes_Load(s_interface_advice_adv_all_dat, 0x46, (int)1);
    mode = 0x1E;
    ResTable_Add(s_interface_advice_0000_mob, 0x1E);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x46, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x46, 1), 0x10A);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x46, 1), 11);
    Mob *task = Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(0x46, 1), -1, 0, 0);
    advice->mob = task;
    *task->packs = mode;
}

void Advice_Unload(Advice *advice)
{
    LayoutRes_Unload(0x46);
    TexBank_Free(0x10A);
    ResTable_Remove(0x1E);
    if ((*(int *)&advice->mob) == 0) {
        return;
    }
    Mob_Delete((Mob *)(*(int *)&advice->mob));
}

bool Advice_Open(void)
{
    if (!g_Advice) {
        struct Advice *advice = 0;
        struct Advice *created = (struct Advice *)Mem_New(0xD0);
        if (created) {
            Advice_Ctor(created);
            advice = created;
        }
        g_Advice = advice;
    }
    return g_Advice != 0;
}

void Advice_Close(void)
{
    if (g_Advice) {
        g_Advice->done = 1;
        g_Advice = 0;
    }
}

int Advice_IsDone(void)
{
    if (g_Advice != 0) {
        return 0;
    }
    return 1;
}

void Advice_Update(Advice *advice)
{
    Advice *state = ((Advice *)&advice->state);
    Advice_CallState(state, advice);
    if (Advice_IsState((ScreenState *)state, Advice_UpdateMotion_method) != 0) {
        Layout_Update(&advice->layout);
    }
    AdviceParams *adviceParams = (&advice->params);
    if (adviceParams->finished.v == 1)
        Advice_Close();
}

void Advice_Draw(Advice *advice)
{
    int result = Advice_IsState(&advice->state, Advice_UpdateMotion_method);
    if (result == 0) {
        return;
    }
    Layout_Draw(&advice->layout);
}

extern const ScreenStateFunc Advice_LoadPack_method;

extern "C" {
extern ScreenStateFunc Advice_NoState_method;

StateOf<AdviceParams> *AdviceState_Ctor(StateOf<AdviceParams> *s)
{
    s->state.current = Advice_NoState_method;
    s->state.previous = Advice_NoState_method;
    s->state.phase = 0;
    s->params.finished = 0;
    return s;
}
}

int Advice_Ctor(Advice *advice)
{
    Task_Ctor((Task *)advice, 0);
    advice->vtable = &Advice_vtable;
    Layout_Init(&advice->layout);
    AdviceState_Ctor((StateOf<AdviceParams> *)&advice->state);
    Task_AddChild(g_RootTask, (Task *)advice);
    Task_SetPriority((Task *)advice, 7);
    Advice_SetState(&advice->state, Advice_LoadPack_method, 0);
    return (int)advice;
}

void Advice_Dtor(Advice *advice, int f)
{
    if (advice) {
        advice->vtable = Advice_vtable;
        AdviceState_Dtor(((char *)&advice->state), 2);
        Layout_Delete(&advice->layout, 2);
        Task_Dtor((Task *)advice, 0);
        if (f & 1)
            Mem_Free(advice);
    }
}

void Advice_UpdateMotion(Advice *menu)
{
    switch (menu->state.phase) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_PlayMotion(layout, 0, 1, 0);
        Layout_ClearFlags(layout, g_LayoutHidden);
        Advice_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_GetFrame(layout);
        if (Layout_IsMotionStop(layout)) {
            Advice_SetPhase(&menu->state, 2);
        }
        break;
    }
    case 2:
        Advice_SetState(&menu->state, Bbc_Unload_method, 0);
        break;
    }
}

void Advice_LoadPack(Advice *advice)
{
    Advice_SetState(&advice->state, Bbc_LoadAssets_method, 0);
}

void Advice_ReleasePack(Advice *advice)
{
    Advice_SetState(&advice->state, Advice_Finish_method, 0);
}

void Advice_Finish(Advice *advice)
{
    unsigned char l0;
    l0 = 1;
    Advice_SetParam(((char *)&advice->state), (const AdviceParams *)(&l0));
}

void Advice_StaticInit(void)
{
    __record_needed_destruction(g_AdviceGlobalDtorNode);
}

void AdviceGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void AdviceState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Advice_CallState(const Advice *advice, Advice *advice2)
{
    if (*((const Fn *)advice))
        (((O *)advice2)->**((const Fn *)advice))();
}

void Advice_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void Advice_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Advice_SetStateRef(state, &copy, force);
}

void Advice_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void Advice_SetParam(void *stateArg, const AdviceParams *adviceParams)
{
    StateOf<AdviceParams> *state = (StateOf<AdviceParams> *)stateArg;
    if (*adviceParams != state->params) {
        AdviceParams *params = &state->params;
        signed char finished = adviceParams->finished;
        params->finished = finished;
    }
}

bool Advice_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Advice_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Advice_StateRefEquals(state, &copy);
}
