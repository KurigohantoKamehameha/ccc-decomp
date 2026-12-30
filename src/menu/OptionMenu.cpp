#include "game/layout_part_pos.h"
#include "game/option_menu.h"
#include "game/array_funcs.h"
#include "game/binder_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/mob.h"
#include "game/number_funcs.h"
#include "game/option_config_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_global_funcs.h"
#include "game/option_menu_globals.h"
#include "game/option_menu_state_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_config_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/selection_parts.h"
#include "game/shop_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/surface_setup.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_globals.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern StateOf<OptionMenuParams> *OptionMenuState_Ctor(StateOf<OptionMenuParams> *s);
extern int g_OptionStageImages[1];
extern int g_OptionDifficultyImages[1];
extern const char *g_OptionBgParts[8];
extern const char *g_OptionMenuShar32x3201Part;
extern int g_OptionDigitImages[1];
extern const char *g_OptionMenuSharNo0101Part;
extern const char *g_OptionMenuSharNo0100Part;
extern const char *g_OptionMenuSharNo0103Part;
extern const char *g_OptionMenuSharNo0102Part;
extern const char *g_OptionMenuOptCgr00Part;
extern const char *g_OptionMenuOptStg00Part;
extern const char *g_OptionMenuOptCgr01Part;
extern const char *g_OptionMenuOptStg03Part;
extern const char *g_OptionMenuOptCgr02Part;
extern const char *g_OptionMenuOptStg01Part;
extern const char *g_OptionMenuOptCgr03Part;
extern const char *g_OptionMenuOptStg02Part;
extern const char *g_OptionMenuOptCgr04Part;
extern const char *g_OptionMenuOptStg05Part;
extern const char *g_OptionMenuOptCgr05Part;
extern const char *g_OptionMenuOptStg06Part;
extern const char *g_OptionMenuOptCgr07Part;
extern const char *g_OptionMenuOptStg07Part;
extern const char *g_OptionMenuOptCgr06Part;
extern ScreenStateFunc OptionMenu_NoState_method;
extern const ScreenStateFunc OptionMenu_UpdateOpen_method, OptionMenu_LoadPack_method, OptionMenu_LoadAssets_method,
    OptionMenu_Unload_method, OptionMenu_ReleasePack_method, OptionMenu_Finish_method, OptionMenu_UpdateMain_method,
    OptionMenu_UpdateClose_method;
extern char s_pack_optionmenu[1], s_interface_option_msg_bin[1], s_interface_option_0000_dat[1],
    s_interface_option_0001_dat[1], s_interface_option_0000_mob[1], s_interface_option_0001_mob[1],
    s_interface_option_option_00_txb[1], s_pack_optionmenu_pak[], s_opt_stg_00[1], s_opt_stg_03[1], s_opt_stg_05[1],
    s_opt_stg_06[1], s_opt_stg_07[1];
extern const char s_shar_32x32_00_4[1], s_shar_32x32_01_3[1], s_shar_icon_00[1], s_shar_csr_00_3[1],
    s_shar_no_01_00_2[1], s_shar_no_01_01[1], s_shar_no_01_02[1], s_shar_no_01_03[1], s_opt_csr_l[1], s_font_00_5[1],
    s_opt_help_00[1];
}

bool OptionMenu_Open(int a)
{
    if (!g_OptionMenu) {
        OptionMenu *r = 0;
        OptionMenu *p = (OptionMenu *)Mem_New(0x900);
        if (p) {
            OptionMenu_Ctor(p, a);
            r = p;
        }
        g_OptionMenu = r;
        g_OptionMenuText.data = 0;
        g_OptionMenuText.size = 0;
    }
    return g_OptionMenu != 0;
}

void OptionMenu_Close(void)
{
    if (g_OptionMenu) {
        g_OptionMenu->done = 1;
        g_OptionMenu = 0;
    }
}

extern "C" void OptionMenu_Start(void)
{
    OptionMenu *menu = g_OptionMenu;
    if (menu) {
        OptionMenuParams params = menu->params;
        params.started = 1;
        OptionMenu_SetParam(&menu->state, &params);
    }
}

int OptionMenu_IsDone(void)
{
    return (*(unsigned int *)&g_OptionMenu) < 1;
}

int OptionMenu_IsReady(void)
{
    if (g_OptionMenu == 0)
        return 0;
    return OptionMenu_IsState(&g_OptionMenu->state, OptionMenu_UpdateOpen_method);
}

OptionMenu *OptionMenu_Ctor(OptionMenu *menu, int layer)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = OptionMenu_vtable;
    Layout_Init(&menu->layout);
    Layout_Init(&menu->layoutB0);
    __vec_new(&menu->surfaces110, 10, 0x50, Surface_Ctor);
    __vec_new(&menu->surfaces430, 10, 0x50, Surface_Ctor);
    __vec_new(&menu->surfaces750, 2, 0x50, Surface_Ctor);
    Layout_Ctor(&menu->indicator);
    FileBuf_Ctor(&menu->text);
    OptionMenuState_Ctor((StateOf<OptionMenuParams> *)&menu->state);
    OptionConfig_Ctor(&menu->config);
    menu->cursor = 0;
    menu->helpChars = 0;
    menu->layer = layer;
    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    OptionMenu_SetState(&menu->state, OptionMenu_LoadPack_method, 0);
    return menu;
}

void OptionMenu_Dtor(OptionMenu *menu, int f)
{
    if (menu) {
        menu->vtable = OptionMenu_vtable;
        OptionMenuState_Dtor(&menu->state, 2);
        FileBuf_Dtor((int)&menu->text, 2);
        Layout_Dtor(&menu->indicator, 2);
        __vec_delete(&menu->surfaces750, 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->surfaces430, 0xA, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(&menu->surfaces110, 0xA, 0x50, Surface_Dtor, 0, 0);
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

void OptionMenu_LoadConfig(OptionMenu *screen)
{
    int saved = g_Save.config.messageSpeed;
    memset(screen->speedRates, 0, sizeof(screen->speedRates));
    int i;
    for (i = 0; i < 4; ++i) {
        g_Save.config.messageSpeed = i;
        MessageSpeed_GetRates(&screen->speedRates[i][0], &screen->speedRates[i][1]);
    }
    g_Save.config.messageSpeed = saved;
    screen->current = g_Save.config;
    SaveConfig defaults;
    SaveConfig_SetDefaults(&defaults);
    screen->defaults = defaults;
    OptionConfig_Set(&screen->config, screen->current.messageSpeed, screen->current.voiceEnabled,
        screen->current.bgmVolume, screen->current.voiceVolume, screen->current.cameraReversed,
        screen->current.difficulty, screen->current.useSavedData);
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
        if (!LayoutRes_Load(s_interface_option_0000_dat, 0x415, (int)1) ||
            !LayoutRes_Load(s_interface_option_0001_dat, 0x416, (int)1) ||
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
    switch (menu->state.phase) {
    case 0:
        Layout_PlayMotion(&menu->layout, 1, 1, 0);
        OptionMenu_SetPhase(&menu->state, 1);
        Binder_UseSavedData((g_Save.config.useSavedData != 0) & 0xFF);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout) && !Binder_IsSwitching())
            OptionMenu_SetState(&menu->state, OptionMenu_Unload_method, 0);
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
    Pak_Release((int)(&s_pack_optionmenu_pak));
    OptionMenu_SetState(&menu->state, OptionMenu_Finish_method, 0);
}

void OptionMenu_Finish(OptionMenu *menu)
{
    struct OptionMenuParams t;
    t.started = menu->params.started;
    t.finished.v = true;
    OptionMenu_SetParam(&menu->state, &t);
}

void OptionMenu_SetStageParts(OptionMenu *optionMenu)
{
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_00, g_OptionStageImages[optionMenu->config.messageSpeed]);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_03, optionMenu->config.voiceEnabled ? 0x13B0012 : 0x13B0013);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_05, optionMenu->config.cameraReversed ? 0x13B0014 : 0x13B0015);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_06, g_OptionDifficultyImages[optionMenu->config.difficulty]);
    Layout_SetPartNamed(&optionMenu->layout, s_opt_stg_07, optionMenu->config.useSavedData ? 0x13B0012 : 0x13B0013);
}

void OptionMenu_ApplyVolume(OptionMenu *optionMenu, SaveConfig *saveConfig)
{
    int p0 = (int)optionMenu;
    SaveConfig *p1 = saveConfig;
    Sound_SetBgmLevel(g_Sound, ((p1->bgmVolume & 0xFF) & 0xFF));
    Sound_SetVoiceLevel(g_Sound, ((p1->voiceVolume & 0xFF) & 0xFF));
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
        Layout_SetFlags(layout, g_LayoutUseKeyOffsets);
        Layout_SetLayer(layout, screen->layer);
        Layout *layoutB0 = &screen->layoutB0;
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
    g_OptionMenuText.data = 0;
    g_OptionMenuText.size = 0;
}

extern "C" {
StateOf<OptionMenuParams> *OptionMenuState_Ctor(StateOf<OptionMenuParams> *s)
{
    s->state.current = OptionMenu_NoState_method;
    s->state.previous = OptionMenu_NoState_method;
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

inline void Tint(Layout *layout, LayoutColor c)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_SetPartAlpha(layout, i, c);
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline int Fade(int c, int k)
{
    return ((k >> 24) & 0xFF) << 24 | ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

extern void OptionMenu_Update(OptionMenu *optionMenu)
{
    OptionMenu_CallState(&optionMenu->state, optionMenu);
    Layout *l = &optionMenu->layout;
    Layout_Update(l);
    Pos2W a(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, g_OptionBgParts[0]), (Vec2 *)&a);
    const char *name = optionMenu->cursor[g_OptionBgParts];
    Pos2W b(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, name), (Vec2 *)&b);
    Pos2W d(b.x, b.y - a.y);
    Pos2W e(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, g_OptionMenuShar32x3201Part), (Vec2 *)&e);
    e = Add(e, d);
    Layout_SetPartPos((Layout *)l, Layout_FindPart((Layout *)l, g_OptionMenuShar32x3201Part), (const Vec2 *)&e);
    Pos2W f(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, s_shar_csr_00_3), (Vec2 *)&f);
    f.y = b.y + 2.0f;
    LayoutColor c = Layout_GetPartColor(l, Layout_FindPart(l, name));
    MenuIndicator_Update(&optionMenu->indicator);
    (*(Pos2W *)&optionMenu->indicator.pos) = f;
    Tint(&optionMenu->indicator, c);
    int row = Min(6, optionMenu->cursor);
    Pos2W g(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, s_opt_csr_l), (Vec2 *)&g);
    g.y += row * 21.0f;
    Layout_SetAllPartOffsets((Layout *)&optionMenu->layoutB0, (const Vec2 *)&g);
    if (optionMenu->cursor >= 7)
        Layout_SetFlags(&optionMenu->layoutB0, g_LayoutHidden);
    else
        Layout_ClearFlags(&optionMenu->layoutB0, g_LayoutHidden);
    Layout_Update(&optionMenu->layoutB0);
    LayoutColor k = Layout_GetPartColorNamed(l, s_opt_csr_l);
    for (int i = 0; i < optionMenu->layoutB0.partCount; i++)
        Layout_SetPartColor(&optionMenu->layoutB0, i, k);
    int n = optionMenu->config.bgmVolume;
    int i = 0;
    Surface *v = ((Surface *)&optionMenu->surfaces430);
    do {
        v->flags |= g_SurfaceHidden;
        i++;
        v++;
    } while (i < 10);
    Pos2W h(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, g_OptionMenuOptCsr01Part), (Vec2 *)&h);
    LayoutColor hc = Layout_GetPartColorNamed(l, g_OptionMenuOptCsr01Part);
    for (int i = 0; i < n; i++) {
        Surface *v = &optionMenu->surfaces430[i];
        v->flags &= ~g_SurfaceHidden;
        v->color = Fade(v->color, hc.word);
        v->pos = h;
        h.x += 11.0f;
    }
    n = optionMenu->config.voiceVolume;
    {
        int i = 0;
        Surface *v = ((Surface *)&optionMenu->surfaces110);
        do {
            v->flags |= g_SurfaceHidden;
            i++;
            v++;
        } while (i < 10);
    }
    Pos2W g2(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)l, Layout_FindPart((Layout *)l, g_OptionMenuOptCsr02Part), (Vec2 *)&g2);
    LayoutColor hd = Layout_GetPartColorNamed(l, g_OptionMenuOptCsr02Part);
    for (int i = 0; i < n; i++) {
        Surface *v = &optionMenu->surfaces110[i];
        v->flags &= ~g_SurfaceHidden;
        v->color = Fade(v->color, hd.word);
        v->pos = g2;
        g2.x += 11.0f;
    }
    OptionMenuParams *ff = &optionMenu->params;
    if (ff->finished.v == 1)
        OptionMenu_Close();
}

inline void Toggle(OptionMenu *optionMenu, unsigned char &v)
{
    if (MenuInput_IsLeftPressed(1)) {
        Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
        v = !v;
    } else if (MenuInput_IsRightPressed(1)) {
        Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
        v = !v;
    }
}

inline void Pick(OptionMenu *optionMenu, int *v, int n)
{
    int r = MenuInput_SelectLeftRight(v, n, 0, 1, 1);
    if (r == 3) {
        Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
        optionMenu->helpChars = 0;
    } else if (r == 4) {
        Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
        optionMenu->helpChars = 0;
    }
}

void OptionMenu_UpdateMain(OptionMenu *optionMenu)
{
    if (MenuInput_IsCrossPressed(1)) {
        OptionMenu_SetState(&optionMenu->state, OptionMenu_UpdateClose_method, 0);
        OptionMenu_ApplyVolume(optionMenu, &optionMenu->current);
    } else if (MenuInput_IsSquarePressed(1)) {
        OptionConfig *optionConfig = &optionMenu->config;
        OptionConfig_Set(optionConfig, optionMenu->defaults.messageSpeed, optionMenu->defaults.voiceEnabled,
            optionMenu->defaults.bgmVolume, optionMenu->defaults.voiceVolume, optionMenu->defaults.cameraReversed,
            optionMenu->defaults.difficulty, optionMenu->defaults.useSavedData);
        {
            SaveConfig c;
            c = OptionConfig_ToSaveConfig(&optionMenu->config);
            OptionMenu_ApplyVolume(optionMenu, &c);
        }
    } else {
        int old = optionMenu->cursor;
        if (MenuInput_SelectUpDown(&optionMenu->cursor, 7, 0, 1) && old != optionMenu->cursor)
            optionMenu->helpChars = 0;
        OptionConfig *optionConfig;
        int prev;
        switch (optionMenu->cursor) {
        case 0:
            Pick(optionMenu, &optionMenu->config.messageSpeed, 3);
            break;
        case 1:
            Toggle(optionMenu, optionMenu->config.voiceEnabled);
            break;
        case 2: {
            prev = optionMenu->config.bgmVolume;
            int r = MenuInput_SelectLeftRightRepeat(&optionMenu->config.bgmVolume, 10, 0, 0);
            if (prev != optionMenu->config.bgmVolume) {
                if (r == 3) {
                    Se_Play(10);
                    Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
                } else if (r == 4) {
                    Se_Play(9);
                    Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
                }
                {
                    SaveConfig c;
                    c = OptionConfig_ToSaveConfig(&optionMenu->config);
                    OptionMenu_ApplyVolume(optionMenu, &c);
                }
            }
            break;
        }
        case 3: {
            prev = optionMenu->config.voiceVolume;
            int r = MenuInput_SelectLeftRightRepeat(&optionMenu->config.voiceVolume, 10, 0, 0);
            if (prev != optionMenu->config.voiceVolume) {
                int up = 0, down = 0;
                if (r == 3) {
                    down = 1;
                    Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
                } else if (r == 4) {
                    up = 1;
                    Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
                }
                {
                    SaveConfig c;
                    c = OptionConfig_ToSaveConfig(&optionMenu->config);
                    OptionMenu_ApplyVolume(optionMenu, &c);
                }
                if (up == 1)
                    Se_Play(9);
                if (down == 1)
                    Se_Play(10);
            }
            break;
        }
        case 4:
            Toggle(optionMenu, optionMenu->config.cameraReversed);
            break;
        case 5:
            Pick(optionMenu, &optionMenu->config.difficulty, 2);
            break;
        case 6:
            Toggle(optionMenu, optionMenu->config.useSavedData);
            break;
        case 7:
            if (MenuInput_IsCirclePressed(-1)) {
                {
                    SaveConfig c;
                    g_Save.config = OptionConfig_ToSaveConfig(&optionMenu->config);
                    c = OptionConfig_ToSaveConfig(&optionMenu->config);
                    OptionMenu_ApplyVolume(optionMenu, &c);
                }
                OptionMenu_SetState(&optionMenu->state, OptionMenu_UpdateClose_method, 0);
                Se_Play(4);
            }
            break;
        }
    }
    OptionMenu_SetStageParts(optionMenu);
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = Add(a, b);
    return a;
}

inline Pos2W Scale(const Pos2W &a, float k)
{
    Pos2W r = Vfpu_Vec2Scale(&a, k);
    return r;
}

inline int Alpha(int k)
{
    return (k >> 24) & 0xFF;
}

inline void SetFade(Surface &surface, int k)
{
    int a = Alpha(k);
    surface.color =
        a << 24 | ((surface.color >> 16) & 0xFF) << 16 | ((surface.color >> 8) & 0xFF) << 8 | (surface.color & 0xFF);
}

inline void SetRgb(LayoutColor &c, unsigned char r, unsigned char g, unsigned char b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Pc(Surface &surface, const LayoutColor &c)
{
    surface.color = c.word;
}

inline void PaintA(OptionMenu *optionMenu, const LayoutColor &c)
{
    Pc(optionMenu->surfaces750[0], c);
    for (int i = 0; i < 10; i++)
        Pc(optionMenu->surfaces430[i], c);
}

inline void PaintB(OptionMenu *optionMenu, const LayoutColor &c)
{
    Pc(optionMenu->surfaces750[1], c);
    for (int i = 0; i < 10; i++)
        Pc(optionMenu->surfaces110[i], c);
}

inline void Dark(LayoutColor &c)
{
    c.rgba[0] = 13;
    c.rgba[1] = 48;
    c.rgba[2] = 72;
}

static inline void DrawOptionHelp(OptionMenu *optionMenu, int a, int b, Pos2W &pt, Pos2W &sz)
{
    const char *text = (const char *)Chunk_Find(&optionMenu->text, optionMenu->cursor);
    Layout_ReadPartPos((Layout *)&optionMenu->layout, s_font_00_5, pt);
    pt.x -= 8.0f;
    Layout_DrawWrappedText((Layout *)&optionMenu->layout, (const Vec2 *)&pt, (const Vec2 *)&sz, text, a, b,
        optionMenu->helpChars, 0x50, -1, 0, 3);
    int &helpChars = optionMenu->helpChars;
    helpChars++;
    const char *nm = s_opt_help_00;
    if (optionMenu->cursor == 7)
        Layout_ShowPartNamed(&optionMenu->layout, nm, 0);
    else
        Layout_ShowPartNamed(&optionMenu->layout, nm, 1);
}

static inline void DrawLayoutsAndSurfaces(OptionMenu *optionMenu)
{
    Layout_Draw(&optionMenu->layout);
    Layout_Draw(&optionMenu->layoutB0);
    MenuIndicator_Draw(&optionMenu->indicator);
    for (int i = 0; i < 10; i++) {
        optionMenu->surfaces110[i].Draw();
        optionMenu->surfaces430[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        optionMenu->surfaces750[i].Draw();
}

static inline void DarkenPart(OptionMenu *optionMenu, const char *const &part, LayoutColor &color)
{
    color = Layout_GetPartColorNamed(&optionMenu->layout, part);
    Dark(color);
    Layout_SetPartColorNamed(&optionMenu->layout, part, color);
}

static inline void LightenPart(OptionMenu *optionMenu, const char *const &part, LayoutColor &color)
{
    color = Layout_GetPartColorNamed(&optionMenu->layout, part);
    int lit = color.rgba[3] << 24 | 0x71F7FF;
    color.word = lit;
    Layout_SetPartColorNamed(&optionMenu->layout, part, color);
}

#define HIGHLIGHT_ROW(row, label, value)                                                                               \
    case row: {                                                                                                        \
        LayoutColor labelColor, valueColor;                                                                            \
        DarkenPart(optionMenu, label, labelColor);                                                                     \
        DarkenPart(optionMenu, value, valueColor);                                                                     \
        break;                                                                                                         \
    }

#define HIGHLIGHT_ROW(row, label, value)                                                                               \
    case row: {                                                                                                        \
        LayoutColor labelColor, valueColor;                                                                            \
        DarkenPart(optionMenu, label, labelColor);                                                                     \
        DarkenPart(optionMenu, value, valueColor);                                                                     \
        break;                                                                                                         \
    }

static inline void MoveToLastDigit(Pos2W &pos)
{
    pos.x += g_SmallDigitWidth * 2.0f;
    pos.x -= 3.0f;
    pos.y -= 2.0f;
}

static inline void SetNumberColor(OptionMenu *optionMenu, int row, LayoutColor &partColor, LayoutColor &color)
{
    color.word = partColor.word;
    if (optionMenu->cursor == row)
        SetRgb(color, 13, 48, 72);
}

#define DRAW_VOLUME(setting, row, mark, onesPart, tensPart)                                                            \
    {                                                                                                                  \
        int volume = setting;                                                                                          \
        Pos2W pos(0.0f, 0.0f);                                                                                         \
        int digits = Number_CountDigits(volume);                                                                       \
        if (digits == 2) {                                                                                             \
            Layout_ReadPartPos(&optionMenu->layout, tensPart, pos);                                                    \
        } else if (digits == 1) {                                                                                      \
            Pos2W sum;                                                                                                 \
            Pos2W onesPos(0.0f, 0.0f);                                                                                 \
            Layout_ReadPartPos(&optionMenu->layout, onesPart, onesPos);                                                \
            Pos2W tensPos(0.0f, 0.0f);                                                                                 \
            Layout_ReadPartPos(&optionMenu->layout, tensPart, tensPos);                                                \
            pos = Scale(sum = Add(onesPos, tensPos), 0.5f);                                                            \
        }                                                                                                              \
        LayoutColor partColor = Layout_GetPartColorNamed(&optionMenu->layout, tensPart);                               \
        if (volume > 0) {                                                                                              \
            Pos2W size;                                                                                                \
            MoveToLastDigit(pos);                                                                                      \
            LayoutColor color;                                                                                         \
            SetNumberColor(optionMenu, row, partColor, color);                                                         \
            Number_DrawEx(g_OptionDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&pos, volume, digits - 1, 1, \
                color.word, 1, 15, 0, 0);                                                                              \
            optionMenu->surfaces750[mark].flags |= g_SurfaceHidden;                                                    \
        } else {                                                                                                       \
            optionMenu->surfaces750[mark].flags &= ~g_SurfaceHidden;                                                   \
            Layout_ReadPartPos(&optionMenu->layout, onesPart, pos);                                                    \
            pos += Pos2W(-10.0f, 0.0f);                                                                                \
            optionMenu->surfaces750[mark].pos = pos;                                                                   \
            SetFade(optionMenu->surfaces750[mark], partColor.word);                                                    \
        }                                                                                                              \
    }

#define DRAW_VOLUME(setting, row, mark, onesPart, tensPart)                                                            \
    {                                                                                                                  \
        int volume = setting;                                                                                          \
        Pos2W pos(0.0f, 0.0f);                                                                                         \
        int digits = Number_CountDigits(volume);                                                                       \
        if (digits == 2) {                                                                                             \
            Layout_ReadPartPos(&optionMenu->layout, tensPart, pos);                                                    \
        } else if (digits == 1) {                                                                                      \
            Pos2W sum;                                                                                                 \
            Pos2W onesPos(0.0f, 0.0f);                                                                                 \
            Layout_ReadPartPos(&optionMenu->layout, onesPart, onesPos);                                                \
            Pos2W tensPos(0.0f, 0.0f);                                                                                 \
            Layout_ReadPartPos(&optionMenu->layout, tensPart, tensPos);                                                \
            pos = Scale(sum = Add(onesPos, tensPos), 0.5f);                                                            \
        }                                                                                                              \
        LayoutColor partColor = Layout_GetPartColorNamed(&optionMenu->layout, tensPart);                               \
        if (volume > 0) {                                                                                              \
            Pos2W size;                                                                                                \
            MoveToLastDigit(pos);                                                                                      \
            LayoutColor color;                                                                                         \
            SetNumberColor(optionMenu, row, partColor, color);                                                         \
            Number_DrawEx(g_OptionDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&pos, volume, digits - 1, 1, \
                color.word, 1, 15, 0, 0);                                                                              \
            optionMenu->surfaces750[mark].flags |= g_SurfaceHidden;                                                    \
        } else {                                                                                                       \
            optionMenu->surfaces750[mark].flags &= ~g_SurfaceHidden;                                                   \
            Layout_ReadPartPos(&optionMenu->layout, onesPart, pos);                                                    \
            pos += Pos2W(-10.0f, 0.0f);                                                                                \
            optionMenu->surfaces750[mark].pos = pos;                                                                   \
            SetFade(optionMenu->surfaces750[mark], partColor.word);                                                    \
        }                                                                                                              \
    }

void OptionMenu_Draw(OptionMenu *optionMenu)
{
    if (OptionMenu_IsState(&optionMenu->state, OptionMenu_UpdateOpen_method) ||
        OptionMenu_IsState(&optionMenu->state, OptionMenu_UpdateMain_method) ||
        OptionMenu_IsState(&optionMenu->state, OptionMenu_UpdateClose_method)) {
        DRAW_VOLUME(optionMenu->config.bgmVolume, 2, 0, g_OptionMenuSharNo0100Part, g_OptionMenuSharNo0101Part)
        DRAW_VOLUME(optionMenu->config.voiceVolume, 3, 1, g_OptionMenuSharNo0102Part, g_OptionMenuSharNo0103Part)
        {
            Pos2W un;
            int i = optionMenu->config.messageSpeed << 1;
            int a = optionMenu->speedRates[0][i];
            int b = optionMenu->speedRates[0][i + 1];
            Pos2W pt(0.0f, 0.0f);
            Pos2W sz(g_DefaultTextSize, g_DefaultTextSize);
            DrawOptionHelp(optionMenu, a, b, pt, sz);
        }
    }
    if (optionMenu->cursor != 2) {
        LayoutColor c;
        LightenPart(optionMenu, g_OptionMenuOptCsr01Part, c);
        PaintA(optionMenu, c);
    }
    if (optionMenu->cursor != 3) {
        LayoutColor c;
        LightenPart(optionMenu, g_OptionMenuOptCsr02Part, c);
        PaintB(optionMenu, c);
    }
    switch (optionMenu->cursor) {
        HIGHLIGHT_ROW(0, g_OptionMenuOptCgr00Part, g_OptionMenuOptStg00Part)
        HIGHLIGHT_ROW(1, g_OptionMenuOptCgr01Part, g_OptionMenuOptStg03Part)
    case 2: {
        LayoutColor c0, c1;
        DarkenPart(optionMenu, g_OptionMenuOptCgr02Part, c0);
        DarkenPart(optionMenu, g_OptionMenuOptStg01Part, c1);
        PaintA(optionMenu, c0);
        break;
    }
    case 3: {
        LayoutColor c0, c1;
        DarkenPart(optionMenu, g_OptionMenuOptCgr03Part, c0);
        DarkenPart(optionMenu, g_OptionMenuOptStg02Part, c1);
        PaintB(optionMenu, c0);
        break;
    }
        HIGHLIGHT_ROW(4, g_OptionMenuOptCgr04Part, g_OptionMenuOptStg05Part)
        HIGHLIGHT_ROW(5, g_OptionMenuOptCgr05Part, g_OptionMenuOptStg06Part)
        HIGHLIGHT_ROW(6, g_OptionMenuOptCgr07Part, g_OptionMenuOptStg07Part)
    case 7: {
        LayoutColor c0;
        DarkenPart(optionMenu, g_OptionMenuOptCgr06Part, c0);
        break;
    }
    }
    DrawLayoutsAndSurfaces(optionMenu);
}

#undef DRAW_VOLUME

#undef DRAW_VOLUME

#undef HIGHLIGHT_ROW

#undef HIGHLIGHT_ROW
