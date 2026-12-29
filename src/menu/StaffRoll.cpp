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
extern char s_interface_staffroll_staffroll_dat[1], s_interface_staffroll_staffroll_font_dat[1],
    s_interface_staffroll_staffroll_mob[1], s_interface_staffroll_staffroll_01_txb[1],
    s_interface_staffroll_staffroll_02_txb[1], s_interface_staffroll_staffroll_03_txb[1],
    s_effect_field_ef_staffroll_efp[1];
}

bool StaffRoll_Open(void)
{
    if (!g_StaffRoll) {
        struct StaffRoll *staffRoll = 0;
        struct StaffRoll *p = (struct StaffRoll *)Mem_New(0x150);
        if (p) {
            StaffRoll_Ctor(p);
            staffRoll = p;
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

void StaffRoll_Update(int arg0)
{
    int new_var;
    StaffRoll_CallState((void *)(arg0 + 0x110), (void *)arg0);
    Layout_Update((Layout *)(arg0 + 0x50));
    new_var = 0x124;
    Layout_Update((Layout *)(arg0 + 0xB0));
    if ((*((unsigned char *)(((signed char *)(arg0 + new_var)) + 1))) == 1) {
        StaffRoll_Close();
    }
}

void StaffRoll_Draw(StaffRoll *roll)
{
    Layout_NegatePriorities((Layout *)((char *)&roll->layout));
    Layout_Draw((Layout *)((char *)&roll->layout));
    Layout_RestorePriorities((Layout *)((char *)&roll->layout));
    Layout_Draw((Layout *)((char *)&roll->layoutB0));
}

extern const ScreenStateFunc StaffRoll_LoadPack_method;
extern StateOf<StaffRollParams> *StaffRollState_Ctor(StateOf<StaffRollParams> *s);

int StaffRoll_Ctor(StaffRoll *roll)
{
    int iVar1;
    unsigned int uVar2;

    Task_Ctor((Task *)roll, 0);
    roll->vtable = &StaffRoll_vtable;
    Layout_Init((Layout *)((char *)&roll->layout));
    Layout_Init((Layout *)((char *)&roll->layoutB0));
    StaffRollState_Ctor((StateOf<StaffRollParams> *)&roll->state);
    roll->page = 0;
    roll->frame = 0;
    roll->effectCount = 0;
    uVar2 = 0;
    iVar1 = (int)roll;
    do {
        *(unsigned int *)(iVar1 + 0x130) = 0;
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 4;
    } while (uVar2 < 7);
    Task_AddChild(g_RootTask, (Task *)roll);
    Task_SetPriority((Task *)roll, 2);
    StaffRoll_SetState(&roll->state, StaffRoll_LoadPack_method, 0);
    return (int)roll;
}

void StaffRoll_Dtor(StaffRoll *roll, int f)
{
    if (roll) {
        roll->vtable = (void *)StaffRoll_vtable;
        StaffRollState_Dtor(((char *)&roll->state), 2);
        Layout_Delete(&roll->layoutB0, 2);
        Layout_Delete(&roll->layout, 2);
        Task_Dtor((Task *)roll, 0);
        if (f & 1)
            Mem_Free(roll);
    }
}

void StaffRoll_UpdateMain(StaffRoll *roll)
{
    unsigned int step;
    Layout *layout = &roll->layout;
    int ready = Layout_IsMotionStop(layout);
    Layout *layoutB0 = &roll->layoutB0;
    if (ready && Layout_IsMotionStop(layoutB0)) {
        step = ++roll->page;
        if (step >= 3)
            StaffRoll_SetState(&roll->state, StaffRoll_Unload_method, 0);
        else {
            Layout_PlayMotion(layout, g_StaffRollMotionsA[step], 1, 0);
            Layout_PlayMotion(layoutB0, roll->page[g_StaffRollMotionsB], 1, 0);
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
    int temp_a0;
    unsigned int var_s3;
    void *var_s2;

    Layout_Release((Layout *)(void *)((char *)&roll->layoutB0));
    Layout_Release((Layout *)(void *)((char *)&roll->layout));
    if (EffectSystem_IsOpen() != 0) {
        EffectSystem_Close();
    }
    var_s3 = 0;
    var_s2 = roll;
    do {
        temp_a0 = (*(int *)((char *)var_s2 + 0x130));
        if (temp_a0 != 0) {
            Effect_Delete((Effect *)temp_a0);
            (*(int *)((char *)var_s2 + 0x130)) = 0;
        }
        var_s3 += 1;
        var_s2 = (void *)((signed char *)var_s2 + 4);
    } while (var_s3 < 7U);
    if (g_StaffRollEffectPack != 0) {
        EffectSystem_RemovePack(g_StaffRollEffectPack);
        File_Free((void *)g_StaffRollEffectPack);
    }
    TexBank_Free(0x198);
    TexBank_Free(0x197);
    TexBank_Free(0x196);
    ResTable_Remove(0x445);
    LayoutRes_Unload(0x449);
    LayoutRes_Unload(0x446);
    StaffRoll_SetState((ScreenState *)(void *)((char *)&roll->state), StaffRoll_ReleasePack_method, 0);
}

void StaffRoll_ReleasePack(StaffRoll *roll)
{
    StaffRoll_SetState(&roll->state, StaffRoll_Finish_method, 0);
}

struct V {
    unsigned char v;
    bool f;
};

void StaffRoll_Finish(StaffRoll *roll)
{
    struct V t;
    t.v = roll->params.f0;
    t.f = true;
    StaffRoll_SetParam(((char *)&roll->state), (const StaffRollParams *)&t);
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
        if (!LayoutRes_Load(s_interface_staffroll_staffroll_dat, 0x446, (void *)1) ||
            !LayoutRes_Load(s_interface_staffroll_staffroll_font_dat, 0x449, (void *)1)) {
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
        g_StaffRollEffectPack = (int)File_Load(s_effect_field_ef_staffroll_efp, 0, 0, -1, 0, 0);
        if (g_StaffRollEffectPack)
            EffectSystem_AddPack((int)g_StaffRollEffectPack, 1, 0);
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        StaffRoll_SetPhase(&roll->state, 1);
        break;
    case 1:
        Layout *l = &roll->layout;
        Layout_Setup(l, 0x446, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(l, roll->page[g_StaffRollMotionsA], 1, 0);
        Layout *m = &roll->layoutB0;
        Layout_Setup(m, 0x449, 0x445, 0x196, 1, 1);
        Layout_PlayMotion(m, roll->page[g_StaffRollMotionsB], 1, 0);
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
    __record_needed_destruction((&g_StaffRollGlobalDtorNode));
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

void StaffRoll_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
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

void StaffRoll_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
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
