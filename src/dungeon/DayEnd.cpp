#include "game/addr.h"
#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/day_end_global_funcs.h"
#include "game/day_end_globals.h"
#include "game/day_end_state_funcs.h"
#include "game/dispatch.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_DayEndGlobalDtorNode;
extern const ScreenStateFunc DayEnd_OpenedStub_method, DayEnd_SetDone_method, DayEnd_LoadAssets_method;
extern ScreenStateFunc DayEnd_NoState_method;
}

void DayEnd_Detach(void)
{
    if (g_DayEnd) {
        g_DayEnd->done = 1;
        g_DayEnd = 0;
    }
}

int DayEnd_IsDone(void)
{
    return (*(unsigned int *)&g_DayEnd) < 1;
}

typedef struct M M;

struct M {
    int x;
};

void DayEnd_Update(DayEnd *dayEnd)
{
    M *state = ((M *)&dayEnd->state);
    DayEnd_CallState(state, dayEnd);
    if (DayEnd_IsState((ScreenState *)state, DayEnd_UpdateOpen_method) ||
        DayEnd_IsState((ScreenState *)state, DayEnd_OpenedStub_method) ||
        DayEnd_IsState((ScreenState *)state, DayEnd_StartOpen_method))
        Layout_Update(&dayEnd->layout);
    if (dayEnd->finished == 1)
        DayEnd_Detach();
}

void DayEnd_Draw(DayEnd *dayEnd)
{
    Layout_Draw(&dayEnd->layout);
}

void DayEnd_Dtor(DayEnd *dayEnd, int flags)
{
    if (dayEnd) {
        dayEnd->vtable = DayEnd_vtable;
        DayEndState_Dtor(dayEnd->state, 2);
        Layout_Delete((Layout *)(Addr)(&dayEnd->layout), 2);
        Task_Dtor((Task *)dayEnd, 0);
        if (flags & 1)
            Mem_Free(dayEnd);
    }
}

void DayEnd_UpdateOpen(DayEnd *dayEnd)
{
    switch (dayEnd->step) {
    case 0:
        Layout_Setup(&dayEnd->layout, 0x43D, 0x43D, 0x271, 1, 1);
        Layout_SetPartNamed(&dayEnd->layout, "bg01", 0x134000C);
        Layout_PlayMotion(&dayEnd->layout, 0, 1, 0);
        dayEnd->seHandle = Se_Play(0x1BE);
        DayEnd_SetPhase((DayEnd *)dayEnd->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dayEnd->layout) == 1 && !Se_IsPlaying(dayEnd->seHandle))
            DayEnd_SetState((ScreenState *)dayEnd->state, DayEnd_StartOpen_method, 0);
        break;
    }
}

void DayEnd_OpenedStub(void)
{
}

void DayEnd_StartOpen(DayEnd *dayEnd)
{
    if (dayEnd->step == 0)
        DayEnd_SetState((ScreenState *)&dayEnd->state, DayEnd_Unload_method, 0);
}

void DayEnd_Unload(DayEnd *dayEnd)
{
    Layout_Release(&dayEnd->layout);
    Sound_FreeBank(g_Sound, 7);
    TexBank_Free(0x271);
    ResTable_Remove(0x43D);
    LayoutRes_Unload(0x43D);
    DayEnd_SetState((ScreenState *)dayEnd->state, DayEnd_SetDone_method, 0);
}

void DayEnd_SetDone(DayEnd *dayEnd)
{
    dayEnd->finished = 1;
}

void DayEnd_InitGlobal(void)
{
    int *dayEndPos;
    dayEndPos = (int *)&g_DayEndPos;
    *((int *)(((signed char *)(&g_DayEndPos)) - -0)) = 0;
    *((int *)(((signed char *)dayEndPos) + 4)) = 0;
    __record_needed_destruction(&g_DayEndGlobalDtorNode, (int *)&g_DayEndPos);
}

void DayEndGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *DayEndState_Ctor(ScreenState *screenState)
{
    screenState->current = DayEnd_NoState_method;
    screenState->previous = DayEnd_NoState_method;
    screenState->phase = 0;
    return screenState;
}

void DayEndState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void DayEnd_CallState(const void *state, DayEnd *dayEnd)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)dayEnd), state);
}

void DayEnd_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void DayEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DayEnd_SetStateRef(state, &copy, force);
}

void DayEnd_SetPhase(DayEnd *dayEnd, int phase)
{
    dayEnd->phase = phase;
}

bool DayEnd_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool DayEnd_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DayEnd_StateRefEquals(state, &copy);
}

DayEnd *DayEnd_Ctor(DayEnd *dayEnd)
{
    Task_Ctor((Task *)dayEnd, 0);
    dayEnd->vtable = &DayEnd_vtable;
    Layout_Init(&dayEnd->layout);
    DayEndState_Ctor((ScreenState *)dayEnd->state);
    dayEnd->seHandle = 0;
    dayEnd->finished = 0;
    Task_AddChild(g_RootTask, (Task *)dayEnd);
    Task_SetPriority((Task *)dayEnd, 7);
    DayEnd_SetState((ScreenState *)dayEnd->state, DayEnd_LoadAssets_method, false);
    return dayEnd;
}
