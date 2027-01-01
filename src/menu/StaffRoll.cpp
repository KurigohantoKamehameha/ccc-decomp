#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/staff_roll.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_state.h"
#include "game/staff_roll_funcs.h"
#include "game/staff_roll_global_funcs.h"
#include "game/staff_roll_globals.h"
#include "game/staff_roll_state_funcs.h"
#include "game/state_of.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern int g_StaffRollTexBanks[3];
extern char g_StaffRollGlobalDtorNode[];
extern int __record_needed_destruction(void *);
extern const ScreenStateFunc StaffRoll_Unload_method, StaffRoll_LoadAssets_method, StaffRoll_ReleasePack_method,
    StaffRoll_Finish_method, StaffRoll_UpdateMain_method;
extern char s_interface_staffroll_staffroll_dat[UNSIZED], s_interface_staffroll_staffroll_font_dat[UNSIZED],
    s_interface_staffroll_staffroll_mob[UNSIZED], s_interface_staffroll_staffroll_01_txb[UNSIZED],
    s_interface_staffroll_staffroll_02_txb[UNSIZED], s_interface_staffroll_staffroll_03_txb[UNSIZED],
    s_effect_field_ef_staffroll_efp[UNSIZED];
}

bool StaffRoll_Open(void)
{
    if (!g_StaffRoll) {
        struct StaffRoll *staffRoll = 0;
        struct StaffRoll *created = (struct StaffRoll *)Mem_New(0x150);
        if (created) {
            StaffRoll_Ctor(created);
            staffRoll = created;
        }
        g_StaffRoll = staffRoll;
    }
    return g_StaffRoll != 0;
}

void StaffRoll_Close(void)
{
    if (g_StaffRoll) {
        g_StaffRoll->done = 1;
        g_StaffRoll = 0;
    }
}

int StaffRoll_IsDone(void)
{
    if (g_StaffRoll != 0) {
        return 0;
    }
    return 1;
}

void StaffRoll_Update(StaffRoll *roll)
{
    StaffRoll_CallState(&roll->state, roll);
    Layout_Update(&roll->layout);
    Layout_Update(&roll->layoutB0);
    StaffRollParams *params = &roll->params;
    if (params->finished == 1)
        StaffRoll_Close();
}

void StaffRoll_Draw(StaffRoll *roll)
{
    Layout_NegatePriorities(&roll->layout);
    Layout_Draw(&roll->layout);
    Layout_RestorePriorities(&roll->layout);
    Layout_Draw(&roll->layoutB0);
}

extern const ScreenStateFunc StaffRoll_LoadPack_method;

extern "C" {
extern ScreenStateFunc StaffRoll_NoState_method;

StateOf<StaffRollParams> *StaffRollState_Ctor(StateOf<StaffRollParams> *s)
{
    s->state.current = StaffRoll_NoState_method;
    s->state.previous = StaffRoll_NoState_method;
    s->state.phase = 0;
    s->params.f0 = 1;
    s->params.finished = 0;
    return s;
}
}

Addr StaffRoll_Ctor(StaffRoll *roll)
{
    Task_Ctor((Task *)roll, 0);
    roll->vtable = &StaffRoll_vtable;
    Layout_Init(&roll->layout);
    Layout_Init(&roll->layoutB0);
    StaffRollState_Ctor((StateOf<StaffRollParams> *)&roll->state);
    roll->page = 0;
    roll->frame = 0;
    roll->effectCount = 0;
    for (unsigned int i = 0; i < 7; i++)
        roll->effects[i] = 0;
    Task_AddChild(g_RootTask, (Task *)roll);
    Task_SetPriority((Task *)roll, 2);
    StaffRoll_SetState(&roll->state, StaffRoll_LoadPack_method, 0);
    return (Addr)roll;
}

void StaffRoll_Dtor(StaffRoll *roll, int flags)
{
    if (roll) {
        roll->vtable = StaffRoll_vtable;
        StaffRollState_Dtor(&roll->state, 2);
        Layout_Delete(&roll->layoutB0, 2);
        Layout_Delete(&roll->layout, 2);
        Task_Dtor((Task *)roll, 0);
        if (flags & 1)
            Mem_Free(roll);
    }
}

void StaffRoll_UpdateMain(StaffRoll *roll)
{
    unsigned int page;
    Layout *layout = &roll->layout;
    int isStopped = Layout_IsMotionStop(layout);
    Layout *layoutB0 = &roll->layoutB0;
    if (isStopped && Layout_IsMotionStop(layoutB0)) {
        page = ++roll->page;
        if (page >= 3)
            StaffRoll_SetState(&roll->state, StaffRoll_Unload_method, 0);
        else {
            Layout_PlayMotion(layout, g_StaffRollMotionsA[page], 1, 0);
            Layout_PlayMotion(layoutB0, g_StaffRollMotionsB[roll->page], 1, 0);
            Layout_SetImageBank(layout, g_StaffRollTexBanks[roll->page]);
            Layout_SetImageBank(layoutB0, g_StaffRollTexBanks[roll->page]);
        }
    }
}

void StaffRoll_LoadPack(StaffRoll *roll)
{
    StaffRoll_SetState(&roll->state, StaffRoll_LoadAssets_method, 0);
}

void StaffRoll_Unload(StaffRoll *roll)
{
    Layout_Release(&roll->layoutB0);
    Layout_Release(&roll->layout);
    if (EffectSystem_IsOpen())
        EffectSystem_Close();
    for (unsigned int i = 0; i < 7; i++) {
        if (roll->effects[i]) {
            Effect_Delete((Effect *)roll->effects[i]);
            roll->effects[i] = 0;
        }
    }
    if (g_StaffRollEffectPack) {
        EffectSystem_RemovePack(g_StaffRollEffectPack);
        File_Free((void *)AS_POINTER(g_StaffRollEffectPack));
    }
    TexBank_Free(0x198);
    TexBank_Free(0x197);
    TexBank_Free(0x196);
    ResTable_Remove(0x445);
    LayoutRes_Unload(0x449);
    LayoutRes_Unload(0x446);
    StaffRoll_SetState(&roll->state, StaffRoll_ReleasePack_method, 0);
}

void StaffRoll_ReleasePack(StaffRoll *roll)
{
    StaffRoll_SetState(&roll->state, StaffRoll_Finish_method, 0);
}

void StaffRoll_Finish(StaffRoll *roll)
{
    struct StaffRollParams next;
    next.f0 = roll->params.f0;
    next.finished.v = true;
    StaffRoll_SetParam(&roll->state, &next);
}

struct Ent {
    int id, frame, c;
};

extern "C" {
extern Ent g_StaffRollEffects[7];
}

void StaffRoll_LoadAssets(StaffRoll *roll)
{
    switch (roll->state.phase) {
    case 0:
        g_StaffRollEffectPack = 0;
        if (!LayoutRes_Load(s_interface_staffroll_staffroll_dat, 0x446, (int)1) ||
            !LayoutRes_Load(s_interface_staffroll_staffroll_font_dat, 0x449, (int)1)) {
            StaffRoll_SetState(&roll->state, StaffRoll_Unload_method, 0);
            return;
        }
        if (!ResTable_Add(s_interface_staffroll_staffroll_mob, 0x445)) {
            StaffRoll_SetState(&roll->state, StaffRoll_Unload_method, 0);
            return;
        }
        if (!TexBank_Load(s_interface_staffroll_staffroll_01_txb, 0x196, 0) ||
            !TexBank_Load(s_interface_staffroll_staffroll_02_txb, 0x197, 0) ||
            !TexBank_Load(s_interface_staffroll_staffroll_03_txb, 0x198, 0)) {
            StaffRoll_SetState(&roll->state, StaffRoll_Unload_method, 0);
            return;
        }
        g_StaffRollEffectPack = (Addr)File_Load(s_effect_field_ef_staffroll_efp, 0, 0, -1, 0, 0);
        if (g_StaffRollEffectPack)
            EffectSystem_AddPack((int)g_StaffRollEffectPack, 1, 0);
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        StaffRoll_SetPhase(&roll->state, 1);
        break;
    case 1:
        Layout *pageLayout = &roll->layout;
        Layout_Setup(pageLayout, 0x446, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(pageLayout, roll->page[g_StaffRollMotionsA], 1, 0);
        Layout *rollLayout = &roll->layoutB0;
        Layout_Setup(rollLayout, 0x449, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(rollLayout, roll->page[g_StaffRollMotionsB], 1, 0);
        for (unsigned int i = 0; i < 7; i++) {
            if (roll->frame == g_StaffRollEffects[i].frame && !roll->effectCount[roll->effects]) {
                roll->effectCount[roll->effects] = EffectSystem_Create(g_StaffRollEffects[i].id, 1);
                roll->effectCount++;
            }
        }
        ScreenFx_StartFade(0, 0, 0, 0);
        ScreenFx_StartFieldFade(0, 0, 0);
        StaffRoll_SetState(&roll->state, StaffRoll_UpdateMain_method, 0);
        break;
    }
}

void StaffRoll_StaticInit(void)
{
    g_StaffRollEffectPack = 0;
    __record_needed_destruction(&g_StaffRollGlobalDtorNode);
}

void StaffRollGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void StaffRollState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void StaffRoll_CallState(const void *state, void *staffRoll)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)staffRoll), state);
}

void StaffRoll_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void StaffRoll_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    StaffRoll_SetStateRef(state, &copy, force);
}

void StaffRoll_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
}

void StaffRoll_SetParam(void *state, const StaffRollParams *staffRollParams)
{
    if (*staffRollParams != ((StateOf<StaffRollParams> *)state)->params) {
        StaffRollParams *params = &((StateOf<StaffRollParams> *)state)->params;
        signed char f0 = staffRollParams->f0;
        signed char finished = staffRollParams->finished;
        params->f0 = f0;
        params->finished = finished;
    }
}
