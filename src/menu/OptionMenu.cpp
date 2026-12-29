#include "game/option_menu.h"
#include "game/binder_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/option_config_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_global_funcs.h"
#include "game/option_menu_globals.h"
#include "game/option_menu_state_funcs.h"
#include "game/pak_funcs.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_config_funcs.h"
#include "game/screen_state.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/surface_setup.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
void __vec_new(void *, int, int, void *);
extern StateOf<OptionMenuParams> *OptionMenuState_Ctor(StateOf<OptionMenuParams> *s);
extern void __vec_delete(void *, int, int, void *, int, int);
extern int g_OptionStageImages[1];
extern int g_OptionDifficultyImages[1];
extern ScreenStateFunc D_089B8860;
extern const ScreenStateFunc OptionMenu_UpdateOpen_method, OptionMenu_LoadPack_method, OptionMenu_LoadAssets_method,
    OptionMenu_Unload_method, OptionMenu_ReleasePack_method, OptionMenu_Finish_method, OptionMenu_UpdateMain_method;
extern char s_pack_optionmenu[1], s_interface_option_msg_bin[1], s_interface_option_0000_dat[1],
    s_interface_option_0001_dat[1], s_interface_option_0000_mob[1], s_interface_option_0001_mob[1],
    s_interface_option_option_00_txb[1], s_pack_optionmenu_pak[], s_opt_stg_00[1], s_opt_stg_03[1], s_opt_stg_05[1],
    s_opt_stg_06[1], s_opt_stg_07[1];
extern const char s_shar_32x32_00_4[1], s_shar_32x32_01_3[1], s_shar_icon_00[1], s_shar_csr_00_3[1],
    s_shar_no_01_00_2[1], s_shar_no_01_01[1], s_shar_no_01_02[1], s_shar_no_01_03[1], s_opt_csr_l[1];
}

void OptionMenu_Close(void)
{
    if (g_OptionMenu) {
        g_OptionMenu->done = 1;
        g_OptionMenu = 0;
    }
}

int OptionMenu_IsDone(void)
{
    return (*(unsigned int *)&g_OptionMenu) < 1;
}

int OptionMenu_IsReady(void)
{
    if ((*(int *)&g_OptionMenu) == 0) {
        return 0;
    }
    int result = OptionMenu_IsState((ScreenState *)((*(int *)&g_OptionMenu) + 2140), OptionMenu_UpdateOpen_method);
    return result;
}

OptionMenu *OptionMenu_Ctor(OptionMenu *menu, int k)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = OptionMenu_vtable;
    Layout_Init(&menu->layout);
    Layout_Init(&menu->layoutB0);
    __vec_new(((char *)&menu->surfaces110), 10, 0x50, Surface_Ctor);
    __vec_new(((char *)&menu->surfaces430), 10, 0x50, Surface_Ctor);
    __vec_new(((char *)&menu->surfaces750), 2, 0x50, Surface_Ctor);
    Layout_Ctor(&menu->indicator);
    FileBuf_Ctor(&menu->text);
    OptionMenuState_Ctor((StateOf<OptionMenuParams> *)&menu->state);
    OptionConfig_Ctor(&menu->config);
    menu->cursor = 0;
    menu->helpChars = 0;
    menu->layer = k;
    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    OptionMenu_SetState(&menu->state, OptionMenu_LoadPack_method, 0);
    return menu;
}

void OptionMenu_Dtor(OptionMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)OptionMenu_vtable;
        OptionMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        Layout_Dtor(&menu->indicator, 2);
        __vec_delete(((char *)&menu->surfaces750), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->surfaces430), 0xA, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->surfaces110), 0xA, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&menu->layoutB0, 2);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}

typedef struct MessageSpeedRates {
    int first;
    int second;
} MessageSpeedRates;

typedef struct ConfigScreen {
    char pad00[0x874];
    char controls[0x24];
    MessageSpeedRates rates[4];
    char pad8B8[4];
    SaveConfig defaults;
    SaveConfig current;
} ConfigScreen;

void OptionMenu_LoadConfig(OptionMenu *screen)
{
    int saved = g_Save.config.messageSpeed;
    memset(((ConfigScreen *)screen)->rates, 0, sizeof(((ConfigScreen *)screen)->rates));
    int i;
    for (i = 0; i < 4; ++i) {
        g_Save.config.messageSpeed = i;
        MessageSpeed_GetRates(&((ConfigScreen *)screen)->rates[i].first, &((ConfigScreen *)screen)->rates[i].second);
    }
    g_Save.config.messageSpeed = saved;
    ((ConfigScreen *)screen)->current = g_Save.config;
    SaveConfig defaults;
    SaveConfig_SetDefaults(&defaults);
    ((ConfigScreen *)screen)->defaults = defaults;
    OptionConfig_Set((OptionConfig *)(((ConfigScreen *)screen)->controls),
        ((ConfigScreen *)screen)->current.messageSpeed, ((ConfigScreen *)screen)->current.voiceEnabled,
        ((ConfigScreen *)screen)->current.bgmVolume, ((ConfigScreen *)screen)->current.voiceVolume,
        ((ConfigScreen *)screen)->current.cameraReversed, ((ConfigScreen *)screen)->current.difficulty,
        ((ConfigScreen *)screen)->current.useSavedData);
}

void OptionMenu_LoadPack(OptionMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_optionmenu, 0, -1, 0, 0);
        OptionMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            OptionMenu_SetState(&menu->state, OptionMenu_LoadAssets_method, false);
        break;
    }
}

void OptionMenu_LoadAssets(OptionMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_OptionMenuText.data = 0;
        g_OptionMenuText.size = 0;
        if (!LayoutRes_Load(s_interface_option_0000_dat, 0x415, (void *)1) ||
            !LayoutRes_Load(s_interface_option_0001_dat, 0x416, (void *)1) ||
            !ResTable_Add(s_interface_option_0000_mob, 0x415) || !ResTable_Add(s_interface_option_0001_mob, 0x416) ||
            !TexBank_Load(s_interface_option_option_00_txb, 0x13B, 0)) {
            OptionMenu_SetState(&menu->state, OptionMenu_Unload_method, 0);
        } else {
            OptionMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(
                (int)s_interface_option_msg_bin, (FileRef *)&g_OptionMenuText.data, (int)&g_OptionMenuText.size)) {
            OptionMenu_SetState(&menu->state, OptionMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_OptionMenuText.data, g_OptionMenuText.size);
            OptionMenu_SetState(&menu->state, OptionMenu_UpdateOpen_method, 0);
        }
        break;
    }
}

void OptionMenu_UpdateClose(OptionMenu *menu)
{
    int temp_a0;

    temp_a0 = menu->state.phase;
    switch (temp_a0) {
    case 0:
        Layout_PlayMotion((Layout *)(void *)((char *)&menu->layout), 1, 1, 0);
        OptionMenu_SetPhase((ScreenState *)(void *)((char *)&menu->state), 1);
        Binder_UseSavedData((g_Save.config.useSavedData != 0) & 0xFF);
        break;
    case 1:
        if ((Layout_IsMotionStop((Layout *)(void *)((char *)&menu->layout)) != 0) && (Binder_IsSwitching() == 0)) {
            OptionMenu_SetState((ScreenState *)(void *)((char *)&menu->state), OptionMenu_Unload_method, 0);
        }
        break;
    }
    OptionMenu_SetStageParts(menu);
}

void OptionMenu_Unload(int arg0)
{
    MenuIndicator_Release((Layout *)(arg0 + 0x7F0));
    Layout_Release((Layout *)(void *)(arg0 + 0xB0));
    Layout_Release((Layout *)(void *)(arg0 + 0x50));
    FileRef_Free((FileRef *)&g_OptionMenuText);
    TexBank_Free(0x13B);
    ResTable_Remove(0x416);
    ResTable_Remove(0x415);
    LayoutRes_Unload(0x416);
    LayoutRes_Unload(0x415);
    OptionMenu_SetState((ScreenState *)(arg0 + 0x85C), OptionMenu_ReleasePack_method, 0);
}

void OptionMenu_ReleasePack(OptionMenu *menu)
{
    Pak_Release((int)((&s_pack_optionmenu_pak)));
    OptionMenu_SetState(&menu->state, OptionMenu_Finish_method, 0);
}

struct V {
    unsigned char v;
    bool f;
};

void OptionMenu_Finish(OptionMenu *menu)
{
    struct V t;
    t.v = menu->params.started;
    t.f = true;
    OptionMenu_SetParam(((char *)&menu->state), (const OptionMenuParams *)&t);
}

void OptionMenu_SetStageParts(OptionMenu *optionMenu)
{
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_00, g_OptionStageImages[optionMenu->config.messageSpeed]);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_03, optionMenu->config.voiceEnabled ? 0x13B0012 : 0x13B0013);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_05, optionMenu->config.cameraReversed ? 0x13B0014 : 0x13B0015);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_06, g_OptionDifficultyImages[optionMenu->config.difficulty]);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_07, optionMenu->config.useSavedData ? 0x13B0012 : 0x13B0013);
}

struct S1 {
    char pad0[0x8];
    int bgmVolume;
    int voiceVolume;
};

void OptionMenu_ApplyVolume(OptionMenu *optionMenu, SaveConfig *saveConfig)
{
    int p0 = (int)optionMenu;
    S1 *p1 = (S1 *)saveConfig;
    Sound_SetBgmLevel((Sound *)g_Sound, ((p1->bgmVolume & 0xFF) & 0xFF));
    Sound_SetVoiceLevel((Sound *)g_Sound, ((p1->voiceVolume & 0xFF) & 0xFF));
}

void OptionMenu_UpdateOpen(OptionMenu *screen)
{
    switch (screen->state.phase) {
    case 0:
        unsigned char *ready = &screen->params.started;
        if (*ready == 1)
            OptionMenu_SetPhase(&screen->state, 1);
        break;
    case 1:
        OptionMenu_LoadConfig(screen);
        Layout *layout = &screen->layout;
        Layout_Setup(layout, 0x415, 0x415, 0x13B, 1, 1);
        Layout_SetFlags(layout, D_08A2933C);
        Layout_SetLayer(layout, screen->layer);
        Layout *layoutB0 = (Layout *)&screen->layoutB0;
        Layout_Setup(layoutB0, 0x416, 0x416, 0x13B, 1, 1);
        MenuIndicator_Init(&screen->indicator);
        PartId names[3] = {{s_shar_32x32_00_4, 0x134000C}, {s_shar_32x32_01_3, 0x134000C}, {s_shar_icon_00, 0x1340011}};
        for (unsigned int i = 0; i < 3; i++)
            Layout_SetPart(layout, Layout_FindPart(layout, names[i].name), names[i].id);
        const char *hide[8] = {s_shar_csr_00_3, s_shar_no_01_00_2, s_shar_no_01_01, s_shar_no_01_02, s_shar_no_01_03,
            s_opt_csr_l, g_OptionMenuOptCsr01Part, g_OptionMenuOptCsr02Part};
        for (unsigned int i = 0; i < 8; i++)
            Layout_ShowPartImageNamed(layout, hide[i], 0);
        for (int i = 0; i < 10; i++) {
            SetupSurface(&screen->surfaces110[i], 0x13B000C, 13);
            SetupSurface(&screen->surfaces430[i], 0x13B000C, 13);
        }
        for (int i = 0; i < 2; i++)
            SetupSurface(&screen->surfaces750[i], 0x13B001B, 13);
        Layout_PlayMotion(layout, 0, 1, 0);
        Layout_PlayMotion(layoutB0, 0, 1, 0);
        for (int i = 0; i < screen->layoutB0.partCount; i++)
            Layout_ShowPart(layoutB0, i, 0);
        OptionMenu_SetPhase(&screen->state, 2);
        break;
    case 2:
        OptionMenu_SetStageParts(screen);
        if (Layout_IsMotionStop(&screen->layout) == 1) {
            for (int i = 0; i < screen->layoutB0.partCount; i++)
                Layout_ShowPart(&screen->layoutB0, i, 1);
            OptionMenu_SetState(&screen->state, OptionMenu_UpdateMain_method, 0);
        }
        break;
    }
}

void OptionMenu_StaticInit(void)
{
    int *new_var;
    new_var = (int *)&g_OptionMenuText;
    *((int *)(((signed char *)(&g_OptionMenuText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
}

extern "C" {
StateOf<OptionMenuParams> *OptionMenuState_Ctor(StateOf<OptionMenuParams> *s)
{
    s->state.current = D_089B8860;
    s->state.previous = D_089B8860;
    s->state.phase = 0;
    s->params.started = 0;
    s->params.finished = 0;
    return s;
}
}

void OptionMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void OptionMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}

void OptionMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void OptionMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    OptionMenu_SetStateRef(state, &copy, force);
}

void OptionMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void OptionMenu_SetParam(void *state, const OptionMenuParams *optionMenuParams)
{
    if (*optionMenuParams != ((StateOf<OptionMenuParams> *)state)->params) {
        OptionMenuParams *params = &((StateOf<OptionMenuParams> *)state)->params;
        signed char started = optionMenuParams->started;
        signed char finished = optionMenuParams->finished;
        params->started = started;
        params->finished = finished;
    }
}

bool OptionMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool OptionMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return OptionMenu_StateRefEquals(state, &copy);
}

void OptionMenuGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
