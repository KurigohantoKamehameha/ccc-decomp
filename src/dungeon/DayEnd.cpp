#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/day_end_global_funcs.h"
#include "game/day_end_globals.h"
#include "game/day_end_state_funcs.h"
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
#include "game/tex_bank_funcs.h"

extern "C" {
extern const ScreenStateFunc D_089BBBC8;
extern char D_089BBC48[1];
extern const ScreenStateFunc D_089BBBE8;
int __record_needed_destruction(int *, int *);
extern int D_08A293F4;
extern ScreenStateFunc D_089BBC50;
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

extern void DayEnd_Update(DayEnd *dayEnd)
{
    M *m = ((M *)&dayEnd->state);
    DayEnd_CallState(m, dayEnd);
    if (DayEnd_IsState((ScreenState *)m, D_089BBBC0) || DayEnd_IsState((ScreenState *)m, D_089BBBC8) ||
        DayEnd_IsState((ScreenState *)m, D_089BBBD0))
        Layout_Update(&dayEnd->layout);
    if (dayEnd->finished == 1)
        DayEnd_Detach();
}

void DayEnd_Draw(DayEnd *dayEnd)
{
    Layout_Draw(&dayEnd->layout);
}

void DayEnd_Dtor(DayEnd *dayEnd, int f)
{
    if (dayEnd) {
        dayEnd->vtable = DayEnd_vtable;
        DayEndState_Dtor(dayEnd->state, 2);
        Layout_Delete((Layout *)(int)(((char *)&dayEnd->layout)), 2);
        Task_Dtor((Task *)dayEnd, 0);
        if (f & 1)
            Mem_Free(dayEnd);
    }
}

void DayEnd_UpdateOpen(DayEnd *dayEnd)
{
    switch (dayEnd->step) {
    case 0:
        Layout_Setup(&dayEnd->layout, 0x43D, 0x43D, 0x271, 1, 1);
        Layout_SetPartNamed(&dayEnd->layout, D_089BBC48, 0x134000C);
        Layout_PlayMotion(&dayEnd->layout, 0, 1, 0);
        dayEnd->seHandle = Se_Play(0x1BE);
        DayEnd_SetPhase((DayEnd *)dayEnd->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dayEnd->layout) == 1 && !Se_IsPlaying(dayEnd->seHandle))
            DayEnd_SetState((ScreenState *)dayEnd->state, D_089BBBD0, 0);
        break;
    }
}

void DayEnd_OpenedStub(void)
{
}

void DayEnd_StartOpen(DayEnd *dayEnd)
{
    if (!(dayEnd->step != 0)) {
        DayEnd_SetState((ScreenState *)((char *)dayEnd + 176), D_089BBBE0, 0);
    }
    return;
}

void DayEnd_Unload(int p0)
{
    Layout_Release((Layout *)(void *)((p0 + 80)));
    Sound_FreeBank((Sound *)g_Sound, 0x7);
    TexBank_Free(0x271);
    ResTable_Remove(0x43D);
    LayoutRes_Unload(0x43D);
    DayEnd_SetState((ScreenState *)(p0 + 176), D_089BBBE8, 0);
}

void DayEnd_SetDone(DayEnd *dayEnd)
{
    dayEnd->finished = 1;
}

void DayEnd_InitGlobal(void)
{
    int *new_var;
    new_var = (int *)&g_DayEndPos;
    *((int *)(((signed char *)(&g_DayEndPos)) - -0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
    __record_needed_destruction(&D_08A293F4, (int *)&g_DayEndPos);
}

void DayEndGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *DayEndState_Ctor(ScreenState *screenState)
{
    screenState->current = D_089BBC50;
    screenState->previous = D_089BBC50;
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

void DayEnd_CallState(const void *f, DayEnd *dayEnd)
{
    if (*((const Fn *)f))
        (((O *)dayEnd)->**((const Fn *)f))();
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

extern void DayEnd_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DayEnd_SetStateRef(state, &copy, force);
}

void DayEnd_SetPhase(DayEnd *dayEnd, int x)
{
    dayEnd->phase = x;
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
