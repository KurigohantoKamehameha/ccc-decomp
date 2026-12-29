#include "game/sg_dir_state_funcs.h"
#include "game/poem_task.h"
#include "game/effect_follow_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/poem_base_globals.h"
#include "game/poem_funcs.h"
#include "game/poem_globals.h"
#include "game/poem_task_funcs.h"
#include "game/poem_task_globals.h"
#include "game/poem_task_state_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern const ScreenStateFunc D_089BD5D0;
extern const ScreenStateFunc D_089BD5E0;
}

void PoemTask_Update(PoemTask *poemTask)
{
    ScreenState *m = ((ScreenState *)&poemTask->state);
    PoemTask_CallState(m, poemTask);
    if (PoemTask_IsState((ScreenState *)m, D_089BD5C8))
        Layout_Update(&poemTask->layout);
    if (poemTask->finished == 1)
        Poem_Close();
}

void PoemTask_Draw(PoemTask *poemTask)
{
    Layout_Draw(&poemTask->layout);
}

void PoemTask_GetLightPos(Vec2W *out, char *obj)
{
    Vec2W pos;
    Layout *layout = (Layout *)(obj + 0x50);
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_GetPartPos(layout, Layout_FindPart(layout, "light"), (Vec2 *)&pos);
    *out = pos;
}

int PoemTask_Ctor(PoemTask *poemTask)
{
    int param_1 = (int)poemTask;
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&PoemTask_vtable;
    *(unsigned char **)(param_1 + 0x48) = (unsigned char *)&PoemTask_ifaceVtable;
    Layout_Init((Layout *)(void *)(param_1 + 0x50));
    PoemTaskState_Ctor((ScreenState *)(unsigned int *)(param_1 + 0xb0));
    *(unsigned int *)(param_1 + 200) = 0;
    *(unsigned char *)(param_1 + 0xcc) = 0;
    *(unsigned char *)(param_1 + 0xcd) = 0;
    *(unsigned int *)(param_1 + 0xd0) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    PoemTask_SetState((ScreenState *)(param_1 + 0xb0), D_089BD5D0, 0);
    return param_1;
}

typedef struct Iface {
    void *vt;
} Iface;

inline void Iface_Dtor(Iface *iface)
{
    if (iface)
        iface->vt = D_08A2D498;
}

typedef struct T {
    char p0[0x44];
    void *vt;
    Iface i;
    int pad4C;
    Layout m50;
    char mB0[4];
} T;

void PoemTask_Dtor(void *s, unsigned int flags)
{
    if ((T *)s) {
        ((T *)s)->vt = PoemTask_vtable;
        ((T *)s)->i.vt = PoemTask_ifaceVtable;
        PoemTaskState_Dtor(((T *)s)->mB0, 2);
        Layout_Delete((Layout *)(int)(&((T *)s)->m50), 2);
        Iface_Dtor(&((T *)s)->i);
        Task_Dtor((Task *)((T *)s), 0);
        if (flags & 1)
            Mem_Free((T *)s);
    }
}

void PoemTask_UpdateOpen(PoemTask *poemTask)
{
    switch (poemTask->step) {
    case 0:
        Layout_Setup(&poemTask->layout, 0x410, 0x41A, 0x18F, 1, 1);
        Layout_PlayMotion(&poemTask->layout, 0, 1, 0);
        EffectFollow_SetTarget((int)poemTask->lightSource);
        PoemTask_SetPhase((PoemTask *)poemTask->state, 1);
        break;
    case 1:
        PoemTask_SpawnLight(poemTask);
        if (Layout_IsMotionStop(&poemTask->layout) == 1)
            PoemTask_SetPhase((PoemTask *)poemTask->state, 2);
        break;
    case 2:
        EffectFollow_ClearTarget();
        PoemTask_SetState((ScreenState *)poemTask->state, D_089BD5D8, 0);
        break;
    }
}

void PoemTask_Unload(PoemTask *poemTask)
{
    Layout_Release((Layout *)((char *)poemTask + 80));
    if (!(poemTask->ownsEffects == 0)) {
        EffectSystem_Close();
    }
    if (!(poemTask->effectPack == 0)) {
        EffectSystem_RemovePack(poemTask->effectPack);
        File_Free((void *)poemTask->effectPack);
        poemTask->effectPack = 0;
    }
    TexBank_Free(0x18F);
    ResTable_Remove(0x41A);
    LayoutRes_Unload(0x410);
    PoemTask_SetState((ScreenState *)((char *)poemTask + 176), D_089BD5E0, 0);
}

void PoemTask_SetDone(PoemTask *poemTask)
{
    poemTask->finished = 1;
}

struct O;
typedef void (O::*Fn)();

void PoemTask_CallState(const void *f, PoemTask *poemTask)
{
    if (*((const Fn *)f))
        (((O *)poemTask)->**((const Fn *)f))();
}

void PoemTask_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void PoemTask_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    PoemTask_SetStateRef(state, &copy, force);
}

void PoemTask_SetPhase(PoemTask *poemTask, int x)
{
    poemTask->phase = x;
}

bool PoemTask_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool PoemTask_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return PoemTask_StateRefEquals(state, &copy);
}
