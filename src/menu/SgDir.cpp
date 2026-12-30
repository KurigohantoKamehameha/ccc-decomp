#include "game/sg_dir.h"
#include "game/array_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/panel_surface.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_dir_global_funcs.h"
#include "game/sg_dir_globals.h"
#include "game/sg_dir_state_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_SgDirGlobalDtorNode;
extern ScreenStateFunc SgDir_NoState_method;
extern const ScreenStateFunc SgDir_UpdateOpen_method, SgDir_UpdateMain_method, SgDir_UpdateClose_method,
    SgDir_LoadAssets_method, SgDir_Unload_method, SgDir_Finish_method;
extern const char s_shar_32x32_01_4[1], s_shar_32x32_02_3[1], s_shar_32x32_03_2[1], s_sg_lv_00[1], s_sg_lv_01[1];
extern char s_interface_sg_dir_sg_dir_all_dat[1], s_interface_sg_dir_sg_dir_mot_mob[1],
    s_interface_sg_dir_sg_dir_txb[1];
}

bool SgDir_Open(int selection)
{
    if (!g_SgDir) {
        g_SgDirText.data = 0;
        g_SgDirText.size = 0;
        SgDir *r = 0;
        SgDir *p = (SgDir *)Mem_New(0x220);
        if (p) {
            SgDir_Ctor((SgDir *)p, selection);
            r = p;
        }
        g_SgDir = r;
    }
    return g_SgDir != 0;
}

void SgDir_Close(void)
{
    if (g_SgDir) {
        g_SgDir->done = 1;
        g_SgDir = 0;
    }
}

int SgDir_IsDone(void)
{
    return (*(unsigned int *)&g_SgDir) < 1;
}

void SgDir_Update(SgDir *dir)
{
    SgDir *sgDir = ((SgDir *)&dir->state);
    SgDir_CallState(sgDir, dir);
    if (SgDir_IsState((ScreenState *)sgDir, SgDir_UpdateOpen_method) ||
        SgDir_IsState((ScreenState *)sgDir, SgDir_UpdateMain_method) ||
        SgDir_IsState((ScreenState *)sgDir, SgDir_UpdateClose_method))
        Layout_Update(&dir->layout);
    if (dir->finished == 1)
        SgDir_Close();
}

void SgDir_Draw(SgDir *dir)
{
    Layout_Draw(&dir->layout);
}

SgDir *SgDir_Ctor(SgDir *menu, int selection)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = (void *)SgDir_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), Surface_Ctor);
    void *sequence = ((char *)&menu->state);
    SgDirState_Ctor((ScreenState *)sequence);
    FileBuf_Ctor(&menu->text);

    menu->kind = selection;
    menu->finished = 0;
    if (menu->kind < 0) {
        menu->kind = 0;
    } else if (menu->kind >= 3) {
        menu->kind = 2;
    }

    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    SgDir_SetState((ScreenState *)sequence, SgDir_LoadAssets_method, 0);
    return menu;
}

void SgDir_Dtor(SgDir *dir, int f)
{
    if (dir) {
        dir->vtable = (void *)SgDir_vtable;
        FileBuf_Dtor((int)((char *)&dir->text), 2);
        SgDirState_Dtor(((char *)&dir->state), 2);
        __vec_delete(((char *)&dir->icons), 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&dir->layout, 2);
        Task_Dtor((Task *)dir, 0);
        if (f & 1)
            Mem_Free(dir);
    }
}

void SgDir_UpdateMain(void)
{
}

void SgDir_UpdateClose(SgDir *dir)
{
    switch (dir->state.phase) {
    case 0:
        Layout_PlayMotion(&dir->layout, 2, 1, 0);
        SgDir_SetPhase(&dir->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dir->layout))
            SgDir_SetState(&dir->state, SgDir_Unload_method, false);
        break;
    }
}

void SgDir_Unload(SgDir *dir)
{
    Layout_Release((Layout *)(void *)(((char *)&dir->layout)));
    Sound_FreeBank((Sound *)g_Sound, 0xD);
    TexBank_Free(0x266);
    ResTable_Remove(0x428);
    LayoutRes_Unload(0x428);
    SgDir_SetState(&dir->state, SgDir_Finish_method, 0);
}

void SgDir_Finish(SgDir *dir)
{
    dir->finished = 1;
}

void SgDir_UpdateOpen(SgDir *menu)
{
    switch (menu->state.phase) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x428, 0x428, 0x266, 1, 1);
        int initial = 0x134000C;
        Layout_SetPartNamed(layout, s_shar_32x32_01_4, initial);
        Layout_SetPartNamed(layout, s_shar_32x32_02_3, initial);
        Layout_SetPartNamed(layout, s_shar_32x32_03_2, initial);
        switch (menu->kind) {
        case 0:
            Layout_SetPartNamed(layout, s_sg_lv_00, 0x2660001);
            Layout_SetPartNamed(layout, s_sg_lv_01, 0x2660002);
            break;
        case 1:
            Layout_SetPartNamed(layout, s_sg_lv_00, 0x2660002);
            Layout_SetPartNamed(layout, s_sg_lv_01, 0x2660003);
            break;
        case 2:
            Layout_SetPartNamed(layout, s_sg_lv_00, 0x2660003);
            Layout_SetPartNamed(layout, s_sg_lv_01, 0x2660004);
            break;
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        Se_Play(0x222);
        SgDir_SetPhase(&menu->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1) {
            SgDir_SetState(&menu->state, SgDir_UpdateClose_method, 0);
        }
        break;
    }
}

void SgDir_StaticInit(void)
{
    g_SgDirText.data = 0;
    g_SgDirText.size = 0;
    __record_needed_destruction(&g_SgDirGlobalDtorNode, (int *)&g_SgDirText);
}

void SgDirGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

ScreenState *SgDirState_Ctor(ScreenState *screenState)
{
    screenState->current = SgDir_NoState_method;
    screenState->previous = SgDir_NoState_method;
    screenState->phase = 0;
    return screenState;
}

void SgDirState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void SgDir_CallState(const SgDir *sgDir, SgDir *sgDir2)
{
    if (*((const Fn *)sgDir))
        (((O *)sgDir2)->**((const Fn *)sgDir))();
}

void SgDir_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void SgDir_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SgDir_SetStateRef(state, &copy, force);
}

void SgDir_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

bool SgDir_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool SgDir_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return SgDir_StateRefEquals(state, &copy);
}

void SgDir_LoadAssets(SgDir *dir)
{
    int iVar1;

    if (dir->state.phase == 0) {
        g_SgDirText.data = 0;
        g_SgDirText.size = 0;
        iVar1 = (int)LayoutRes_Load(s_interface_sg_dir_sg_dir_all_dat, 0x428, (int)1);
        if (((iVar1 == 0) || (iVar1 = (int)ResTable_Add(s_interface_sg_dir_sg_dir_mot_mob, 0x428), iVar1 == 0)) ||
            (iVar1 = TexBank_Load(s_interface_sg_dir_sg_dir_txb, 0x266, 0), iVar1 == 0)) {
            SgDir_SetState(&dir->state, SgDir_Unload_method, 0);
        } else {
            Sound_LoadBank(g_Sound, 0xd);
            SgDir_SetState(&dir->state, SgDir_UpdateOpen_method, 0);
        }
    }
    return;
}
