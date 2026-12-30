#include "game/progress.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/progress_funcs.h"
#include "game/progress_globals.h"
#include "game/progress_state_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/state_of.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_OptionMenuGlobalDtorNode;
extern const ScreenStateFunc Progress_UpdateMain_method, Progress_Unload_method, Progress_LoadAssets_method,
    Progress_ReleasePack_method, Progress_Finish_method;
extern const char s_interface_progress_pro_all_dat[1], s_interface_progress_pgst_mot_mob[1],
    s_interface_progress_0000_txb[1];
}

struct T;

bool Progress_Open(int a)
{
    if (!g_Progress) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0xD0);
        if (p) {
            Progress_Ctor((Progress *)p, a);
            r = p;
        }
        g_Progress = (Progress *)r;
    }
    return g_Progress != 0;
}

void Progress_Close(void)
{
    if (g_Progress) {
        g_Progress->done = 1;
        g_Progress = 0;
    }
}

int Progress_IsDone(void)
{
    if (g_Progress != 0) {
        return 0;
    }
    return 1;
}

void Progress_Update(Progress *progress)
{
    Progress *state = ((Progress *)&progress->state);
    Progress_CallState(state, progress);
    if (Progress_IsState((ScreenState *)state, Progress_UpdateMain_method) != 0) {
        Layout_Update(&progress->layout);
    }
    ProgressParams *progressParams = (&progress->params);
    if (progressParams->finished.v == 1)
        Progress_Close();
}

void Progress_Draw(Progress *progress)
{
    int result = Progress_IsState(&progress->state, Progress_UpdateMain_method);
    if (result == 0) {
        return;
    }
    Layout_Draw(&progress->layout);
}

extern const ScreenStateFunc Progress_LoadPack_method;

extern "C" {
extern ScreenStateFunc Progress_NoState_method;

StateOf<ProgressParams> *ProgressState_Ctor(StateOf<ProgressParams> *s)
{
    s->state.current = Progress_NoState_method;
    s->state.previous = Progress_NoState_method;
    s->state.phase = 0;
    s->params.finished = 0;
    return s;
}
}

int Progress_Ctor(Progress *progress, unsigned int kind)
{
    Task_Ctor((Task *)progress, 0);
    progress->vtable = &Progress_vtable;
    Layout_Init(&progress->layout);
    ProgressState_Ctor((StateOf<ProgressParams> *)&progress->state);
    progress->kind = kind;
    Task_AddChild(g_RootTask, (Task *)progress);
    Task_SetPriority((Task *)progress, 7);
    Progress_SetState(&progress->state, Progress_LoadPack_method, 0);
    return (int)progress;
}

void Progress_Dtor(Progress *progress, int f)
{
    if (progress) {
        progress->vtable = Progress_vtable;
        ProgressState_Dtor(((char *)&progress->state), 2);
        Layout_Delete(&progress->layout, 2);
        Task_Dtor((Task *)progress, 0);
        if (f & 1)
            Mem_Free(progress);
    }
}

void Progress_UpdateMain(Progress *menu)
{
    switch (menu->state.phase) {
    case 0: {
        Layout *layout = &menu->layout;
        int motion = Progress_GetInMotion(menu);
        Layout_PlayMotion(layout, motion, 1, 0);
        Layout_ClearFlags(layout, g_LayoutHidden);
        Progress_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        if (Layout_IsMotionStop(&menu->layout)) {
            Progress_SetPhase(&menu->state, 2);
        }
        break;
    }
    case 2: {
        int motion = Progress_GetNextMotion(menu);
        ScreenState *sequence = &menu->state;
        if (motion >= 0) {
            Layout_PlayMotion(&menu->layout, motion, 1, 0);
            Progress_SetPhase(sequence, 3);
        } else {
            Progress_SetPhase(sequence, 4);
        }
        break;
    }
    case 3: {
        Layout *layout = &menu->layout;
        if (menu->kind == 3) {
            int frame = Layout_GetFrame(layout);
            if (frame == 1 || frame == 0x1A) {
                Se_Play(0x16);
            }
        }
        if (Layout_IsMotionStop(layout)) {
            Progress_SetPhase(&menu->state, 4);
        }
        break;
    }
    case 4:
        Progress_SetState(&menu->state, Progress_Unload_method, 0);
        break;
    }
}

void Progress_LoadPack(Progress *progress)
{
    Progress_SetState(&progress->state, Progress_LoadAssets_method, 0);
}

void Progress_LoadAssets(Progress *menu)
{
    switch (menu->state.phase) {
    case 0: {
        g_ProgressText.data = 0;
        g_ProgressText.size = 0;
        if (!LayoutRes_Load(s_interface_progress_pro_all_dat, 0x443, (int)1)) {
            Progress_SetState(&menu->state, Progress_Unload_method, 0);
        }
        if (!ResTable_Add(s_interface_progress_pgst_mot_mob, 0x443)) {
            Progress_SetState(&menu->state, Progress_Unload_method, 0);
        }
        if (!TexBank_Load((char *)s_interface_progress_0000_txb, 0x192, 0)) {
            Progress_SetState(&menu->state, Progress_Unload_method, 0);
        }
        Progress_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x443, 0x443, 0x192, 1, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Layout_SetLayer(layout, 1);
        Progress_SetState(&menu->state, Progress_UpdateMain_method, 0);
        break;
    }
    }
}

void Progress_Unload(Progress *progress)
{
    Layout_Release((Layout *)(void *)(((char *)&progress->layout)));
    TexBank_Free(0x192);
    ResTable_Remove(0x443);
    LayoutRes_Unload(0x443);
    Progress_SetState(&progress->state, Progress_ReleasePack_method, 0);
}

void Progress_ReleasePack(Progress *progress)
{
    Progress_SetState(&progress->state, Progress_Finish_method, 0);
}

void Progress_Finish(Progress *progress)
{
    unsigned char l0;
    l0 = 1;
    Progress_SetParam(((char *)&progress->state), (const ProgressParams *)(&l0));
}

int Progress_GetInMotion(Progress *progress)
{
    switch (progress->kind) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 2;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 10;
    }
    return 0;
}

unsigned int Progress_GetNextMotion(Progress *progress)
{
    switch (progress->kind) {
    case 0:
        return 9;
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 5;
    case 4:
        return 6;
    case 5:
        return 7;
    case 6:
        return 8;
    case 7:
        return 0xffffffff;
    default:
        return 9;
    }
}

void Progress_StaticInit(void)
{
    g_ProgressText.data = 0;
    g_ProgressText.size = 0;
    __record_needed_destruction(&g_OptionMenuGlobalDtorNode, (int *)&g_ProgressText);
}

void ProgressState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Progress_CallState(const Progress *progress, Progress *progress2)
{
    if (*((const Fn *)progress))
        (((O *)progress2)->**((const Fn *)progress))();
}

void Progress_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void Progress_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Progress_SetStateRef(state, &copy, force);
}

void Progress_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void Progress_SetParam(void *stateArg, const ProgressParams *progressParams)
{
    StateOf<ProgressParams> *state = (StateOf<ProgressParams> *)stateArg;
    if (*progressParams != state->params) {
        ProgressParams *params = &state->params;
        signed char finished = progressParams->finished;
        params->finished = finished;
    }
}

bool Progress_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Progress_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Progress_StateRefEquals(state, &copy);
}
