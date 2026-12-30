#include "game/mission.h"
#include "game/asset_buffer.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mission_funcs.h"
#include "game/mission_global_funcs.h"
#include "game/mission_globals.h"
#include "game/mission_state_funcs.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_MissionGlobalDtorNode;
extern ScreenStateFunc Mission_NoState_method;
extern const ScreenStateFunc Mission_UpdateMotion_method, Mission_Unload_method, Mission_Finish_method;
extern const char s_interface_mission_mission_dat[1], s_interface_mission_mission_mot_mob[1],
    s_interface_mission_mission_txb[1], s_bg01[1], s_font01[1];
}

bool Mission_Open(int a)
{
    if (!g_Mission) {
        g_MissionText.data = 0;
        g_MissionText.size = 0;
        Mission *r = 0;
        Mission *p = (Mission *)Mem_New(0xE0);
        if (p) {
            Mission_Ctor((Mission *)p, a);
            r = p;
        }
        g_Mission = r;
    }
    return g_Mission != 0;
}

void Mission_Close(void)
{
    if (g_Mission) {
        g_Mission->done = 1;
        g_Mission = 0;
    }
}

int Mission_IsDone(void)
{
    return (*(unsigned int *)&g_Mission) < 1;
}

void Mission_Update(Mission *mission)
{
    Mission *state = ((Mission *)&mission->state);
    Mission_CallState(state, mission);
    if (Mission_IsState((ScreenState *)state, Mission_UpdateMotion_method))
        Layout_Update(&mission->layout);
    if (mission->finished == 1)
        Mission_Close();
}

void Mission_Draw(Mission *mission)
{
    Layout_Draw(&mission->layout);
}

extern const ScreenStateFunc Mission_LoadAssets_method;

int Mission_Ctor(Mission *mission, unsigned int kind)
{
    Task_Ctor((Task *)mission, 0);
    mission->vtable = &Mission_vtable;
    Layout_Init((Layout *)((char *)&mission->layout));
    MissionState_Ctor(&mission->state);
    mission->kind = kind;
    mission->fCC = 0;
    mission->finished = 0;
    Task_AddChild(g_RootTask, (Task *)mission);
    Task_SetPriority((Task *)mission, 7);
    Mission_SetState(&mission->state, Mission_LoadAssets_method, 0);
    return (int)mission;
}

void Mission_Dtor(Mission *mission, int f)
{
    if (mission) {
        mission->vtable = Mission_vtable;
        MissionState_Dtor(((char *)&mission->state), 2);
        Layout_Delete(&mission->layout, 2);
        Task_Dtor((Task *)mission, 0);
        if (f & 1)
            Mem_Free(mission);
    }
}

void Mission_LoadAssets(Mission *mission)
{
    AssetBuffer *assets;
    char *request;
    if (mission->state.phase)
        return;
    assets = (&g_MissionText);
    (&g_MissionText)->data = 0;
    assets->size = 0;

    int loaded = (int)LayoutRes_Load(s_interface_mission_mission_dat, 0x43E, (int)1);
    request = ((char *)&mission->state);
    if (loaded) {
        if (!ResTable_Add(s_interface_mission_mission_mot_mob, 0x43E))
            goto fail;
        if (!TexBank_Load((char *)s_interface_mission_mission_txb, 0x272, 0))
            goto fail;
        goto success;
    }
fail:
    Mission_SetState((ScreenState *)request, Mission_Unload_method, 0);
    goto done;
success:
    Mission_SetState((ScreenState *)request, Mission_UpdateMotion_method, 0);
done:
}

void Mission_UpdateMotion(Mission *menu)
{
    switch (menu->state.phase) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x43E, 0x43E, 0x272, 1, 1);
        Layout_SetPartNamed(layout, s_bg01, 0x134000C);
        if (menu->kind == 1) {
            Layout_SetPartNamed(layout, s_font01, 0x2720006);
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        Mission_SetPhase(&menu->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1) {
            Mission_SetPhase(&menu->state, 2);
        }
        break;
    case 2:
        Mission_SetState(&menu->state, Mission_Unload_method, 0);
        break;
    }
}

void Mission_Unload(Mission *mission)
{
    Layout_Release((Layout *)(void *)(((char *)&mission->layout)));
    TexBank_Free(0x272);
    ResTable_Remove(0x43E);
    LayoutRes_Unload(0x43E);
    Mission_SetState(&mission->state, Mission_Finish_method, 0);
}

void Mission_Finish(Mission *mission)
{
    mission->finished = 1;
}

void Mission_StaticInit(void)
{
    g_MissionText.data = 0;
    g_MissionText.size = 0;
    __record_needed_destruction(&g_MissionGlobalDtorNode, (int *)&g_MissionText);
}

void MissionGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *MissionState_Ctor(ScreenState *screenState)
{
    screenState->current = Mission_NoState_method;
    screenState->previous = Mission_NoState_method;
    screenState->phase = 0;
    return screenState;
}

void MissionState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Mission_CallState(const Mission *mission, Mission *mission2)
{
    if (*((const Fn *)mission))
        (((O *)mission2)->**((const Fn *)mission))();
}

void Mission_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void Mission_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Mission_SetStateRef(state, &copy, force);
}

void Mission_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

bool Mission_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Mission_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Mission_StateRefEquals(state, &copy);
}
