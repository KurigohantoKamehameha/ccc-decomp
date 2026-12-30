#include "game/status_menu.h"
#include "game/array_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/equip_funcs.h"
#include "game/equip_globals.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/gauge_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_parts.h"
#include "game/layout_res_funcs.h"
#include "game/level_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/servant_skill_funcs.h"
#include "game/shop_globals.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"
#include "game/status_menu_state_funcs.h"
#include "game/story_flags.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/surface_setup.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern const char *g_StatusMenuStaChaL00Part;
extern const char *g_StatusMenuStaChaS00Part;
extern const char *g_StatusMenuStaChaL02Part;
extern const char *g_StatusMenuStaChaS02Part;
extern const char *g_StatusMenuSharCsr00Part;
extern const char *g_StatusMenuShar32x3201Part;
extern StateOf<StatusMenuParams> *StatusMenuState_Ctor(StateOf<StatusMenuParams> *s);
extern const char *g_StatusMenuParts[24];
extern const char *g_StatusMenuStCls00Part;
extern const char *g_StatusMenuStPointPart;
extern const char *g_StatusMenuStAbiPart;
extern const char *g_StatusMenuStRank08Part;
extern const char *g_StatusMenuStRankBgPart;
extern int g_StatusServantTextSizeReady;
extern Pos2W g_StatusServantTextSize;
extern int g_RankImages[9];
extern int g_ServantClassImages[1];
extern const char *g_StatusMenuStHpGage00Part;
extern const char *g_StatusMenuSharNo0001Part;
extern const char *g_StatusMenuSharNo0010Part;
extern const char *g_StatusMenuSharNo0000Part;
extern const char *g_StatusMenuStMpGage00Part;
extern const char *g_StatusMenuSharNo0011Part;
extern const char *g_StatusMenuSharNo0003Part;
extern const char *g_StatusMenuSharNo0002Part;
extern const char *g_StatusMenuStNo00Part;
extern const char *g_StatusMenuIcon03Part;
extern const char *g_StatusMenuFont03Part;
extern const char *g_StatusMenuPlayerPanelSharNo0004Part;
extern const char *g_StatusMenuStHpGage01Part;
extern const char *g_StatusMenuShar32x3212Part;
extern const char *g_StatusMenuSharNo0501Part;
extern const char *g_StatusMenuSharNo0500Part;
extern int g_StatusRoundDigitImages[10];
extern int g_StatusProfileLineHeightReady;
extern int D_08A2E268;
extern float D_08A2E264;
extern Pos2W D_08A2E270;
extern int g_StatusProfileDigitImages[1];
extern int g_StatusProfileDigitImages2[1];
extern const char *g_StatusMenuProfileStBg01Part;
extern const char *g_StatusMenuProfileShar32x3200Part;
extern const char *g_StatusMenuFont00Part;
extern const char *g_StatusMenuFont04Part;
extern const char *g_StatusMenuIcon00Part;
extern const char *g_StatusMenuFont01Part;
extern const char *g_StatusMenuIcon01Part;
extern const char *g_StatusMenuFont02Part;
extern const char *D_08A291A8;
extern const char *g_StatusMenuSharNo0101Part;
extern const char *g_StatusMenuSharNo0102Part;
extern const char *g_StatusMenuSharNo0005Part;
extern const char *g_StatusMenuProfileSharNo0004Part;
extern const char *g_StatusMenuProfileStBg01Part2;
extern const char *g_StatusMenuPositionSurfacesShar32x3200Part;
extern const char *g_StatusMenuPositionSurfacesStBg01Part;
extern const char *g_StatusMenuPositionSurfacesShar32x3201Part;
extern const char *g_StatusMenuPositionSurfacesShar32x3202Part;
extern const char *g_StatusMenuExtraProfileShar32x3200Part;
extern const char *g_StatusMenuExtraProfileShar32x3202Part;
extern ScreenStateFunc StatusMenu_NoState_method;
extern const ScreenStateFunc StatusMenu_UpdateOpen_method, StatusMenu_UpdateMain_method, StatusMenu_UpdateClose_method,
    StatusMenu_LoadPack_method, StatusMenu_LoadAssets_method, StatusMenu_Unload_method, StatusMenu_ReleasePack_method,
    StatusMenu_Finish_method;
extern char s_pack_statusmenu[1], s_interface_status_msg_bin[1], s_interface_status_0000_dat[1],
    s_interface_status_0000_mob[1], s_interface_status_0000_txb[1], s_pack_statusmenu_pak[];
extern const char s_st_class[1], s_st_hp_01[1], s_shar_no_00_12[1];
}

bool StatusMenu_Open(void)
{
    if (!g_StatusMenu) {
        g_StatusMenuText.data = 0;
        g_StatusMenuText.size = 0;
        struct StatusMenu *r = 0;
        struct StatusMenu *p = (struct StatusMenu *)Mem_New(0xFC0);
        if (p) {
            StatusMenu_Ctor((char *)p);
            r = p;
        }
        g_StatusMenu = r;
    }
    return g_StatusMenu != 0;
}

void StatusMenu_Close(void)
{
    if (g_StatusMenu) {
        g_StatusMenu->done = 1;
        g_StatusMenu = 0;
    }
}

void StatusMenu_Start(void)
{
    if (g_StatusMenu) {
        unsigned char started = 1;
        StatusMenu_SetParam((char *)&g_StatusMenu->state, &started);
    }
}

int StatusMenu_IsDone(void)
{
    return (*(unsigned int *)&g_StatusMenu) < 1;
}

int StatusMenu_IsReady(void)
{
    if (g_StatusMenu == 0)
        return 0;
    return StatusMenu_IsState(&g_StatusMenu->state, StatusMenu_UpdateOpen_method);
}

inline Pos2W Add(Pos2W &a, Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

void StatusMenu_Update(StatusMenu *menu)
{
    StatusMenu_CallState(((char *)&menu->state), menu);
    if (StatusMenu_IsState(&menu->state, StatusMenu_UpdateOpen_method) ||
        StatusMenu_IsState(&menu->state, StatusMenu_UpdateMain_method) ||
        StatusMenu_IsState(&menu->state, StatusMenu_UpdateClose_method)) {
        bool hide;
        if (CharaAssets_IsLoaded()) {
            int a = CharaAssets_GetPlayerImage();
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaL00Part, a);
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaS00Part, a);
            int c = CharaAssets_GetPartnerImage();
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaL02Part, c);
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaS02Part, c);
            hide = menu->row == 5;
        } else {
            CharaAssets_Update();
            hide = menu->row == 5;
        }
        if (!hide) {
            Pos2W pos;
            pos.x = 0;
            pos.y = 0;
            Layout_GetPartPos(
                &menu->layout, (int)(void *)Layout_FindPart(&menu->layout, g_StatusMenuSharCsr00Part), (Vec2 *)&pos);
            Pos2W off;
            float x = menu->column, y = menu->row;
            off.x = x * 217.0f;
            off.y = y * 21.0f;
            pos = Add(pos, off);
            Layout_SetPartOffsetNamed(&menu->layout, g_StatusMenuShar32x3201Part, (const Vec2 *)&off);
        }
        Layout_Update(&menu->layout);
        StatusMenu_UpdatePlayerPanel(menu);
        StatusMenu_UpdateServantPanel(menu);
        StatusMenu_PositionSurfaces(menu);
    }
    if (menu->finished == 1)
        StatusMenu_Close();
}

void StatusMenu_Draw(StatusMenu *menu)
{
    Layout_Draw(&menu->layout);
    ScreenState *state = &menu->state;
    if (StatusMenu_IsState(state, StatusMenu_UpdateOpen_method) ||
        StatusMenu_IsState(state, StatusMenu_UpdateMain_method) ||
        StatusMenu_IsState(state, StatusMenu_UpdateClose_method)) {
        StatusMenu_DrawProfile(menu);
        StatusMenu_DrawServantProfile(menu);
        StatusMenu_DrawExtraProfile(menu);
        StatusMenu_DrawPlayerPanel((StatusMenuPanel *)&menu->player);
        StatusMenu_DrawServantPanel((Board *)&menu->servant);
        StatusMenu_DrawExtraPanel(&menu->extra);
    }
}

char *StatusMenu_Ctor(char *s)
{
    Task_Ctor((Task *)s, 0);
    ((StatusMenu *)s)->vtable = StatusMenu_vtable;
    Layout_Init((Layout *)(0x50 + s));
    __vec_new(s + 0xB0, 2, 0x50, Surface_Ctor);
    Surface_Ctor((Surface *)(0x150 + s));
    __vec_new(s + 0x1A0, 2, 0x50, Surface_Ctor);
    __vec_new(s + 0x240, 2, 0x50, Surface_Ctor);
    Gauge_Ctor((Gauge *)(0x2E0 + s));
    Gauge_Ctor((Gauge *)(0x320 + s));
    __vec_new(0x360 + s, 5, 0x50, Surface_Ctor);
    __vec_new(0x4F0 + s, 5, 0x50, Surface_Ctor);
    __vec_new(s + 0x680, 5, 0x50, Surface_Ctor);
    __vec_new(0x810 + s, 5, 0x50, Surface_Ctor);
    __vec_new(s + 0x9A0, 2, 0x50, Surface_Ctor);
    Surface_Ctor((Surface *)(0xA40 + s));
    Gauge_Ctor((Gauge *)(0xA90 + s));
    Gauge_Ctor((Gauge *)(s + 0xAD0));
    __vec_new(s + 0xB10, 10, 0x50, Surface_Ctor);
    Surface_Ctor((Surface *)(s + 0xE30));
    Surface_Ctor((Surface *)(0xE80 + s));
    Surface_Ctor((Surface *)(0xED0 + s));
    Layout_Ctor((Layout *)(s + 0xF20));
    FileBuf_Ctor((FileRef *)(0xF80 + s));
    StatusMenuState_Ctor((StateOf<StatusMenuParams> *)(s + 0xF8C));
    StatusMenu *statusMenu = (StatusMenu *)s;
    statusMenu->finished = 0;
    statusMenu->page = -1;
    statusMenu->shownPage = -1;
    statusMenu->skillsOpen = -1;
    int x = 0;
    statusMenu->column = x;
    int y = 0;
    statusMenu->row = y;
    Task_AddChild(g_RootTask, (Task *)s);
    Task_SetPriority((Task *)s, 7);
    StatusMenu_SetState((ScreenState *)(0xF8C + s), StatusMenu_LoadPack_method, 0);
    return s;
}

void StatusMenu_Dtor(int param_1, unsigned int param_2)
{
    if (param_1 != 0) {
        *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&StatusMenu_vtable;
        StatusMenuState_Dtor((void *)(param_1 + 0xf8c), 2);
        FileBuf_Dtor(param_1 + 0xf80, 2);
        Layout_Dtor((Layout *)(int)(Layout *)(param_1 + 0xf20), 2);
        if (param_1 + 0xb10 != 0) {
            Surface_Dtor((Surface *)(void *)(param_1 + 0xed0), 2);
            Surface_Dtor((Surface *)(void *)(param_1 + 0xe80), 2);
            Surface_Dtor((Surface *)(void *)(param_1 + 0xe30), 2);
            __vec_delete((void *)(param_1 + 0xb10), 10, 0x50, Surface_Dtor, 0, 0);
        }
        if (param_1 + 0x360 != 0) {
            Gauge_Dtor(param_1 + 0xad0, 2);
            Gauge_Dtor(param_1 + 0xa90, 2);
            Surface_Dtor((Surface *)(void *)(param_1 + 0xa40), 2);
            __vec_delete((void *)(param_1 + 0x9a0), 2, 0x50, Surface_Dtor, 0, 0);
            __vec_delete((void *)(param_1 + 0x810), 5, 0x50, Surface_Dtor, 0, 0);
            __vec_delete((void *)(param_1 + 0x680), 5, 0x50, Surface_Dtor, 0, 0);
            __vec_delete((void *)(param_1 + 0x4f0), 5, 0x50, Surface_Dtor, 0, 0);
            __vec_delete((void *)(param_1 + 0x360), 5, 0x50, Surface_Dtor, 0, 0);
        }
        if (param_1 + 0xb0 != 0) {
            Gauge_Dtor(param_1 + 800, 2);
            Gauge_Dtor(param_1 + 0x2e0, 2);
            __vec_delete((void *)(param_1 + 0x240), 2, 0x50, Surface_Dtor, 0, 0);
            __vec_delete((void *)(param_1 + 0x1a0), 2, 0x50, Surface_Dtor, 0, 0);
            Surface_Dtor((Surface *)(void *)(param_1 + 0x150), 2);
            __vec_delete((void *)(param_1 + 0xb0), 2, 0x50, Surface_Dtor, 0, 0);
        }
        Layout_Delete((Layout *)(int)(Layout *)(param_1 + 0x50), 2);
        Task_Dtor((Task *)param_1, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free((void *)param_1);
        }
    }
}

void StatusMenu_LoadPack(StatusMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_statusmenu, 0, -1, 0, 0);
        StatusMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            StatusMenu_SetState(&menu->state, StatusMenu_LoadAssets_method, false);
        break;
    }
}

void StatusMenu_LoadAssets(StatusMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_StatusMenuText.data = 0;
        g_StatusMenuText.size = 0;
        CharaAssets_Request();
        if (!LayoutRes_Load(s_interface_status_0000_dat, 0x407, (int)1) ||
            !ResTable_Add(s_interface_status_0000_mob, 0x407) || !TexBank_Load(s_interface_status_0000_txb, 0x136, 0)) {
            StatusMenu_SetState(&menu->state, StatusMenu_Unload_method, 0);
        } else {
            StatusMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(
                (int)s_interface_status_msg_bin, (FileRef *)&g_StatusMenuText.data, (int)&g_StatusMenuText.size)) {
            StatusMenu_SetState(&menu->state, StatusMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_StatusMenuText.data, g_StatusMenuText.size);
            StatusMenu_SetState(&menu->state, StatusMenu_UpdateOpen_method, 0);
        }
        break;
    }
}

struct PartFlag {
    int part;
    int flag;
};

extern "C" {
extern PartFlag g_StatusMenuPartImages[18];
}

void StatusMenu_UpdateOpen(StatusMenu *status)
{
    switch (status->state.phase) {
    case 0:
        unsigned char *ready = &status->params.started.v;
        if (*ready == 1)
            StatusMenu_SetPhase(&status->state, 1);
        break;
    case 1: {
        Layout *layout = &status->layout;
        Layout_Setup(layout, 0x407, 0x407, 0x136, 1, 1);
        for (unsigned int i = 0; i < 18; i++)
            Layout_SetPartNamed(layout, (const char *)g_StatusMenuPartImages[i].part, g_StatusMenuPartImages[i].flag);
        for (unsigned int i = 0; i < 24; i++)
            Layout_ShowPartNamed(layout, (g_StatusMenuParts[i]), 0);
        StatusMenu_SetupSurfaces((StatusMenu *)&status->player);
        StatusMenu_SetupServantSurfaces(&status->servant);
        StatusMenu_SetupExtraSurfaces((Surface *)&status->extra);
        MenuIndicator_Init(&status->indicator);
        Layout_PlayMotion(layout, 4, 0, 0);
        StatusMenu_SetPhase(&status->state, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&status->layout) == 1) {
            status->page = 0;
            status->shownPage = 0;
            status->skillsOpen = 0;
            StatusMenu_SetState(&status->state, StatusMenu_UpdateMain_method, 0);
        }
        break;
    }
}

void StatusMenu_UpdateClose(void *oArg)
{
    StatusMenu *statusMenu = (StatusMenu *)oArg;
    switch (statusMenu->state.phase) {
    case 0: {
        int m = 6;
        if (statusMenu->page == 0)
            m = 5;
        Layout_PlayMotion(&statusMenu->layout, m, 0, 0);
    }
        StatusMenu_SetPhase(&statusMenu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&statusMenu->layout))
            StatusMenu_SetState(&statusMenu->state, StatusMenu_Unload_method, 0);
        break;
    }
}

void StatusMenu_Unload(int arg0)
{
    CharaAssets_Free();
    StatusMenu_ReleaseGauges((StatusPlayerPanel *)(arg0 + 0xB0));
    StatusMenu_ReleaseServantGauges((StatusServantPanel *)(arg0 + 0x360));
    StatusMenu_ReleaseExtraPanel(arg0 + 0xB10);
    MenuIndicator_Release((Layout *)(arg0 + 0xF20));
    Layout_Release((Layout *)(void *)(arg0 + 0x50));
    FileRef_Free((FileRef *)&g_StatusMenuText);
    TexBank_Free(0x136);
    ResTable_Remove(0x407);
    LayoutRes_Unload(0x407);
    StatusMenu_SetState((ScreenState *)(arg0 + 0xF8C), StatusMenu_ReleasePack_method, 0);
}

void StatusMenu_ReleasePack(StatusMenu *menu)
{
    Pak_Release((int)((&s_pack_statusmenu_pak)));
    StatusMenu_SetState(&menu->state, StatusMenu_Finish_method, 0);
}

void StatusMenu_Finish(StatusMenu *menu)
{
    menu->finished = 1;
}

void StatusMenu_ReleaseGauges(StatusPlayerPanel *panel)
{
    Gauge_Release(((char *)&panel->mpGauge));
    Gauge_Release(((char *)&panel->hpGauge));
}

struct Widget {
    char pad[0x44];
    virtual ~Widget();
    virtual void draw();
};

struct Part : Widget {
    int f48;
    int f4C;
};

struct StatusMenuPanel {
    Part top[2];
    Surface back;
    Part mid[2];
    Part low[2];
    Gauge left;
    Gauge right;
};

void StatusMenu_DrawPlayerPanel(StatusMenuPanel *panel)
{
    for (int i = 0; i < 2; i++)
        panel->top[i].draw();
    Surface_Draw(&panel->back);
    for (int i = 0; i < 2; i++)
        panel->mid[i].draw();
    for (int i = 0; i < 2; i++)
        panel->low[i].draw();
    Gauge_Draw(&panel->left);
    Gauge_Draw(&panel->right);
}

static inline void ShowSurface(Surface *surface, int layer)
{
    surface->enabled = 1;
    surface->priority = layer;
    int color = surface->color;
    int red = (color >> 16) & 255;
    int green = (color >> 8) & 255;
    surface->color = (red << 16) | (green << 8) | (color & 255);
}

void StatusMenu_SetupServantSurfaces(StatusServantPanel *panel)
{
    for (int i = 0; i < 5; ++i) {
        Surface_SetResource(&panel->frames[i], 0x1360039);
        ShowSurface(&panel->frames[i], 13);
        Surface_SetResource(&panel->statIcons[i], 0x136000D + i);
        ShowSurface(&panel->statIcons[i], 13);
        Surface_SetResource(&panel->ranks[i], 0x134004C);
        ShowSurface(&panel->ranks[i], 14);
        Surface_SetResource(&panel->bars[i], 0x136003B);
        ShowSurface(&panel->bars[i], 13);
    }
    for (int i = 0; i < 2; ++i) {
        Surface_SetResource(&panel->slashes[i], 0x1340020);
        ShowSurface(&panel->slashes[i], 13);
    }
    Surface_SetResource(&panel->skillIcon, 0x1340007);
    ShowSurface(&panel->skillIcon, 13);
    Gauge *first = &panel->hpGauge;
    Vec2A start, end;
    start.x = 86.0f;
    start.y = 5.0f;
    end.x = 0.0f;
    end.y = 0.0f;
    Gauge_Setup(first, (const Vec2W *)&start, &end, 0x1360027, 1, 8, 1.0f);
    Gauge *second = &panel->mpGauge;
    end.x = 86.0f;
    end.y = 5.0f;
    start.x = 0.0f;
    start.y = 0.0f;
    Gauge_Setup(second, (const Vec2W *)&end, &start, 0x136002E, 1, 8, 1.0f);
}

void StatusMenu_ReleaseServantGauges(StatusServantPanel *panel)
{
    Gauge_Release(((char *)&panel->mpGauge));
    Gauge_Release(((char *)&panel->hpGauge));
}

struct Board {
    Part a[5];
    Part b[5];
    Part c[5];
    Part d[5];
    Part e[2];
    Surface back;
    Gauge left;
    Gauge right;
};

void StatusMenu_DrawServantPanel(Board *board)
{
    for (int i = 0; i < 5; i++) {
        board->a[i].draw();
        board->b[i].draw();
        board->c[i].draw();
        board->d[i].draw();
    }
    for (int i = 0; i < 2; i++)
        board->e[i].draw();
    Surface_Draw(&board->back);
    Gauge_Draw(&board->left);
    Gauge_Draw(&board->right);
}

void StatusMenu_SetupExtraSurfaces(Surface *surfaces)
{
    SetupSurface(&surfaces[10], 0x134004A, 14);
    SetupSurface(&surfaces[11], 0x134000A, 14);
    SetupSurface(&surfaces[12], 0x1360047, 14);
    int i = 0;
    for (; i < 10; ++i) {
        SetupSurface(&surfaces[i], 0x1340045, 13);
    }
}

void StatusMenu_ReleaseExtraPanel(int arg0)
{
}

struct Base {
    char p[0x44];
    virtual ~Base();
    virtual void Update();
};

struct It : Base {
    int a, b;
};

struct DrawExtraPanelView {
    It items[10];
    Surface a, b, c;
};

void StatusMenu_DrawExtraPanel(void *oArg)
{
    DrawExtraPanelView *menu = (DrawExtraPanelView *)oArg;
    Surface_Draw(&menu->a);
    Surface_Draw(&menu->b);
    Surface_Draw(&menu->c);
    for (int i = 0; i < 10; i++)
        menu->items[i].Update();
}

void StatusMenu_UpdateMain(StatusMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(0)) {
            bool ok = 0;
            if (menu->page == 0)
                ok = 1;
            else if (menu->page == 1) {
                if (menu->skillsOpen == 1) {
                    menu->skillsOpen = 0;
                    Layout_PlayMotion(&menu->layout, 2, 0, 0);
                    StatusMenu_SetPhase(&menu->state, 1);
                } else
                    ok = 1;
            }
            if (ok == 1) {
                Se_Play(SE_CANCEL);
                StatusMenu_SetState(&menu->state, StatusMenu_UpdateClose_method, 0);
            } else
                Se_Play(SE_CANCEL);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsRPressed(0)) {
            if (menu->skillsOpen == 0) {
                if (menu->page == 0) {
                    Layout_PlayMotion(&menu->layout, 0, 0, 0);
                    menu->page = 1;
                } else if (menu->page == 1) {
                    Layout_PlayMotion(&menu->layout, 3, 0, 0);
                    menu->page = 0;
                }
                StatusMenu_SetPhase(&menu->state, 1);
                Se_Play(0x2D);
            }
        } else if (MenuInput_IsSquarePressed(0)) {
            if (menu->page == 1) {
                bool ok = 0;
                if (menu->skillsOpen == 0) {
                    menu->skillsOpen = 1;
                    Layout_PlayMotion(&menu->layout, 1, 0, 0);
                    ok = 1;
                } else if (menu->skillsOpen == 1) {
                    menu->skillsOpen = 0;
                    Layout_PlayMotion(&menu->layout, 2, 0, 0);
                    ok = 1;
                }
                if (ok) {
                    StatusMenu_SetPhase(&menu->state, 1);
                    Se_Play(SE_SWITCH_TAB);
                }
            }
        } else if (menu->page == 1 && menu->skillsOpen == 1) {
            if (MenuInput_IsLeftRightShoulderPressed(0)) {
                if (((int *)&menu->row)[0] < 5) {
                    Se_Play(SE_CURSOR);
                    menu->column = menu->column == 0;
                }
            } else
                MenuInput_SelectUpDown(((int *)&menu->row), 5, 0, 1);
        }
        break;
    case 1:
        if (Layout_GetFrame(&menu->layout) == 10 && menu->page != menu->shownPage) {
            if (menu->shownPage == 0)
                menu->shownPage = 1;
            else if (menu->shownPage == 1)
                menu->shownPage = 0;
        }
        if (Layout_IsMotionStop(&menu->layout))
            StatusMenu_SetPhase(&menu->state, 0);
        break;
    }
}

struct __attribute__((aligned(16))) V {
    float x, y;
    int z, w;

    V()
    {
        x = 0.0f;
        y = 0.0f;
    }

    void Set(float a, float b)
    {
        x = a;
        y = b;
    }
};

inline void Alpha(Surface *surf, int c)
{
    int k = surf->color;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_UpdateServantPanel(StatusMenu *statusMenu)
{
    StatusMenu *menu = statusMenu;
    int id = -1;
    Layout *layout = &menu->layout;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        id = 0x136001C;
        break;
    case CHARA_ARCHER:
        id = 0x136001D;
        break;
    case CHARA_CASTER:
        id = 0x136001E;
        break;
    case CHARA_GILGAMESH:
        id = 0x1360051;
        Layout_SetPartNamed(layout, s_st_class, 0x136004C);
        break;
    case CHARA_ELIZABETH_PARTNER:
        id = 0x1360052;
        break;
    }
    Layout_SetPartNamed(layout, g_StatusMenuStCls00Part, id);
    V a;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuStPointPart), (Vec2 *)&a);
    LayoutColor ca = Layout_GetPartColorNamed(layout, g_StatusMenuStPointPart);
    V b;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuStAbiPart), (Vec2 *)&b);
    LayoutColor cb = Layout_GetPartColorNamed(layout, g_StatusMenuStAbiPart);
    V c;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuStRank08Part), (Vec2 *)&c);
    LayoutColor cc = Layout_GetPartColorNamed(layout, g_StatusMenuStRank08Part);
    V d;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuStRankBgPart), (Vec2 *)&d);
    LayoutColor cd = Layout_GetPartColorNamed(layout, g_StatusMenuStRankBgPart);
    for (int i = 0; i < 5; i++) {
        (*(V *)&menu->servant.frames[i]) = a;
        Alpha(&menu->servant.frames[i], ca.word);
        a.y += 22.0f;
        (*(V *)&menu->servant.statIcons[i]) = b;
        Alpha(&menu->servant.statIcons[i], cb.word);
        b.y += 22.0f;
        (*(V *)&menu->servant.ranks[i]) = c;
        Alpha(&menu->servant.ranks[i], cc.word);
        c.y += 22.0f;
        (*(V *)&menu->servant.bars[i]) = d;
        Alpha(&menu->servant.bars[i], cd.word);
        d.y += 22.0f;
    }
}

struct Para {
    char p[0x48];
    int maxHp, maxMp, hp, mp, strength, endurance, agility, magic;
    short luck;
};

inline int Shade(LayoutColor &c)
{
    return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000);
}

inline unsigned int Clamp(int v, unsigned int lo, unsigned int hi)
{
    bool b = v < (int)lo;
    unsigned int r;
    if (b)
        r = lo;
    else {
        r = hi;
        r = r < (unsigned int)v ? r : v;
    }
    return r;
}

inline unsigned int Rank(int n)
{
    return Clamp(EnemyId_GetBand(n), 0, 8);
}

inline void SetA(Surface *surface, int c)
{
    int k = surface->color;
    surface->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_DrawServantProfile(void *menu)
{
    StatusMenu *drawServantProfile = (StatusMenu *)menu;
    Save *save = &g_Save;
    StatusMenu_GetServantTextId((StatusMenu *)menu, save->servantId, save->servantCostume);
    Para *para = (Para *)&save->servantParam;
    if (!g_StatusServantTextSizeReady) {
        g_StatusServantTextSizeReady = 1;
        g_StatusServantTextSize.x = 12.0f;
        g_StatusServantTextSize.y = 12.0f;
    }
    {
        int now = para->hp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&drawServantProfile->layout,
                Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0001Part),
                (Vec2 *)&p);
            p.y += 2.0f;
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0001Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, now, 3, 0, c.word, 1, 15,
                1, Shade(c));
        }
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&drawServantProfile->layout,
                Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0010Part),
                (Vec2 *)&p);
            LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0010Part);
            drawServantProfile->servant.slashes[0].pos = p;
            drawServantProfile->servant.slashes[0].color = c.word;
        }
        int max = para->maxHp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&drawServantProfile->layout,
                Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0000Part),
                (Vec2 *)&p);
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0000Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, max, 3, 1, c.word, 1, 15,
                1, Shade(c));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&drawServantProfile->layout,
            Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuStHpGage00Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuStHpGage00Part);
        Gauge_SetPos(&drawServantProfile->servant.hpGauge, &p);
        Gauge_SetColor(&drawServantProfile->servant.hpGauge, c.word);
        float r;
        if (max <= 0)
            r = 0.0f;
        else
            r = (float)now / max;
        Gauge_SetRate(&drawServantProfile->servant.hpGauge, r);
    }
    {
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&drawServantProfile->layout,
                Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0011Part),
                (Vec2 *)&p);
            drawServantProfile->servant.slashes[1].pos = p;
            LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0011Part);
            drawServantProfile->servant.slashes[1].color = c.word;
        }
        int now = para->mp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&drawServantProfile->layout,
                Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0003Part),
                (Vec2 *)&p);
            p.y += 2.0f;
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0003Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, now, 3, 0, c.word, 1, 15,
                1, Shade(c));
        }
        int max = para->maxMp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&drawServantProfile->layout,
                Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0002Part),
                (Vec2 *)&p);
            p.y += 2.0f;
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0002Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, max, 3, 0, c.word, 1, 15,
                1, Shade(c));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&drawServantProfile->layout,
            Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuStMpGage00Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuStMpGage00Part);
        Gauge_SetPos(&drawServantProfile->servant.mpGauge, &p);
        Gauge_SetColor(&drawServantProfile->servant.mpGauge, c.word);
        float r;
        if (max <= 0)
            r = 0.0f;
        else
            r = (float)now / max;
        Gauge_SetRate(&drawServantProfile->servant.mpGauge, r);
    }
    {
        unsigned int k = Rank(para->strength);
        Surface_SetResource(&drawServantProfile->servant.ranks[0], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->endurance);
        Surface_SetResource(&drawServantProfile->servant.ranks[1], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->agility);
        Surface_SetResource(&drawServantProfile->servant.ranks[2], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->magic);
        Surface_SetResource(&drawServantProfile->servant.ranks[3], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->luck);
        Surface_SetResource(&drawServantProfile->servant.ranks[4], g_RankImages[k]);
    }
    {
        Pos2W u;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&drawServantProfile->layout,
            Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuStNo00Part), (Vec2 *)&p);
        p.y += 2.0f;
        LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuStNo00Part);
        LayoutColor d = c;
        if (d.rgba[3] > 0x96)
            d.rgba[3] = 0x96;
        Pos2W z(12.0f, 12.0f);
        p.x -= z.x * 1.5f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, para->strength, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, para->endurance, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, para->agility, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, para->magic, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(g_ServantClassImages, (Vec2A *)&z, (Vec2A *)&p, para->luck, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&drawServantProfile->layout,
            Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuIcon03Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuIcon03Part);
        drawServantProfile->servant.skillIcon.pos = p;
        SetA(&drawServantProfile->servant.skillIcon, c.word);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&drawServantProfile->layout,
            Layout_FindPart((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuFont03Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuFont03Part);
        c.rgba[0] = 0xF0;
        c.rgba[1] = 0xF0;
        c.rgba[2] = 0xF0;
        int id = -1;
        if (drawServantProfile->shownPage == 0) {
            switch (save->playerId) {
            case 0:
                id = save->playerOutfit + 0x64;
                break;
            case 1:
                id = save->playerOutfit + 0x68;
                break;
            }
        } else if (drawServantProfile->shownPage == 1) {
            switch (save->servantId) {
            case CHARA_SABER:
                id = save->servantCostume;
                break;
            case CHARA_ARCHER:
                id = save->servantCostume + 5;
                break;
            case CHARA_CASTER:
                id = save->servantCostume + 10;
                break;
            case CHARA_GILGAMESH:
                id = save->servantCostume + 15;
                break;
            case CHARA_ELIZABETH_PARTNER:
                id = 20;
                break;
            }
        }
        const char *text = (const char *)Chunk_Find(((char *)&drawServantProfile->text), id);
        if (text)
            Layout_DrawText(&drawServantProfile->layout, (const Vec2 *)&p, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                text, c.word, 16, 3);
    }
}

int StatusMenu_GetServantTextId(void *self, int kind, int level)
{
    switch (kind) {
    case CHARA_SABER:
        switch (level) {
        case CHARA_MAN:
            return 0x28;
        case CHARA_WOMAN:
            return 0x29;
        case CHARA_RIN:
            return 0x2A;
        case CHARA_RANI:
            return 0x2B;
        case CHARA_SHINJI:
            return 0x2C;
        }
        break;
    case CHARA_ARCHER:
        switch (level) {
        case CHARA_MAN:
            return 0x2E;
        case CHARA_WOMAN:
            return 0x2F;
        case CHARA_RIN:
            return 0x30;
        case CHARA_RANI:
            return 0x31;
        case CHARA_SHINJI:
            return 0x32;
        }
        break;
    case CHARA_CASTER:
        switch (level) {
        case CHARA_MAN:
            return 0x34;
        case CHARA_WOMAN:
            return 0x35;
        case CHARA_RIN:
            return 0x36;
        case CHARA_RANI:
            return 0x37;
        case CHARA_SHINJI:
            return 0x38;
        }
        break;
    case CHARA_GILGAMESH:
        switch (level) {
        case CHARA_MAN:
            return 0x3A;
        case CHARA_RIN:
            return 0x3B;
        case CHARA_RANI:
            return 0x3D;
        case CHARA_SHINJI:
            return 0x3C;
        }
        break;
    case CHARA_ELIZABETH_PARTNER:
        return 0x40;
    }
    return -1;
}

void StatusMenu_StaticInit(void)
{
    g_StatusMenuText.data = 0;
    g_StatusMenuText.size = 0;
}

extern "C" {
StateOf<StatusMenuParams> *StatusMenuState_Ctor(StateOf<StatusMenuParams> *s)
{
    s->state.current = StatusMenu_NoState_method;
    s->state.previous = StatusMenu_NoState_method;
    s->state.phase = 0;
    s->params.started = 0;
    return s;
}
}

void StatusMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (StatusMenu::*Fn)();

void StatusMenu_CallState(const void *f, StatusMenu *statusMenu)
{
    if (*((const Fn *)f))
        (statusMenu->**((const Fn *)f))();
}

void StatusMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void StatusMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    StatusMenu_SetStateRef(state, &copy, force);
}

void StatusMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

bool StatusMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool StatusMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return StatusMenu_StateRefEquals(state, &copy);
}

struct Stat {
    short f0, lv, f4, f6, f8, fA, fC, fE, f10, max, cur;
};

void StatusMenu_UpdatePlayerPanel(StatusMenu *statusMenu)
{
    Stat *st = (Stat *)&g_Save.masterId;
    int max = st->max;
    int cur = st->cur;
    V a;
    Layout *layout = (Layout *)((char *)&statusMenu->layout);
    Layout_GetPartPos(layout, Layout_FindPart(layout, s_st_hp_01), (Vec2 *)&a);
    a.y += 12.0f;
    LayoutColor ca = Layout_GetPartColorNamed(layout, g_StatusMenuPlayerPanelSharNo0004Part);
    {
        V e;
        Layout_GetPartPos(layout, Layout_FindPart(layout, s_shar_no_00_12), (Vec2 *)&e);
        (*(V *)&statusMenu->player.slash.pos) = e;
        statusMenu->player.slash.color = ca.word;
    }
    V b;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuStHpGage01Part), (Vec2 *)&b);
    LayoutColor cb = Layout_GetPartColorNamed(layout, g_StatusMenuStHpGage01Part);
    Gauge_SetPos((Gauge *)((char *)&statusMenu->player.hpGauge), (const Pos2W *)&b);
    Gauge_SetColor((Gauge *)((char *)&statusMenu->player.hpGauge), cb.word);
    Gauge_SetRate((Gauge *)((char *)&statusMenu->player.hpGauge), max <= 0 ? 0.0f : (float)cur / (float)max);
    V c;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuShar32x3212Part), (Vec2 *)&c);
    LayoutColor cc = Layout_GetPartColorNamed(layout, g_StatusMenuShar32x3212Part);
    Gauge_SetPos((Gauge *)((char *)&statusMenu->player.mpGauge), (const Pos2W *)&c);
    int col = 0xC8FFFFFF;
    if (cc.rgba[3] < 0xC8)
        col = (cc.rgba[3] << 24) | 0xFFFFFF;
    Gauge_SetColor((Gauge *)((char *)&statusMenu->player.mpGauge), col);
    int need = Level_GetNextExp(g_Save.servantLevel);
    int rest = need - g_Save.nextExp;
    float rate = 0.0f;
    if (rest > 0)
        rate = (float)rest / (float)need;
    Gauge_SetRate((Gauge *)((char *)&statusMenu->player.mpGauge), rate);
    int lv = st->lv;
    int tens = lv / 10;
    if (tens < 0)
        tens = 0;
    else if (tens >= 10)
        tens = 9;
    {
        V d;
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuSharNo0501Part), (Vec2 *)&d);
        LayoutColor cd = Layout_GetPartColorNamed(layout, g_StatusMenuSharNo0501Part);
        if (tens == 0 && cd.rgba[3] > 0x96)
            cd.rgba[3] = 0x96;
        (*(V *)&statusMenu->player.bars[0].pos) = d;
        Alpha(&statusMenu->player.bars[0], cd.word);
        Surface_SetResource((Surface *)&statusMenu->player.bars[0], g_StatusRoundDigitImages[tens]);
    }
    int ones = lv % 10;
    {
        V f;
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuSharNo0500Part), (Vec2 *)&f);
        LayoutColor cf = Layout_GetPartColorNamed(layout, g_StatusMenuSharNo0500Part);
        (*(V *)&statusMenu->player.bars[1].pos) = f;
        Alpha(&statusMenu->player.bars[1], cf.word);
        Surface_SetResource((Surface *)&statusMenu->player.bars[1], g_StatusRoundDigitImages[ones]);
    }
}

union TintColor {
    int word;
    unsigned char rgba[4];
};

struct Name {
    char a[0xC], b[0xC], c[0xC];
};

struct DrawProfilePara {
    char p[8];
    short paramPoints;
    char q[8];
    short masterMaxMp, masterMp;
    int totalExp, nextExp;
};

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = Add(a, b);
    return a;
}

inline int Alpha(int k)
{
    return (k >> 24) & 0xFF;
}

inline void SetFade(Surface &s, int k)
{
    int a = Alpha(k);
    s.color = a << 24 | ((s.color >> 16) & 0xFF) << 16 | ((s.color >> 8) & 0xFF) << 8 | (s.color & 0xFF);
}

extern void StatusMenu_DrawProfile(StatusMenu *statusMenu)
{
    if (!g_StatusProfileLineHeightReady) {
        g_StatusProfileLineHeightReady = 1;
        D_08A2E264 = g_DefaultTextSize - 6.0f;
    }
    Name *nm = (Name *)&g_Save.familyName;
    DrawProfilePara *t = (DrawProfilePara *)&g_Save.masterId;
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont00Part), (Vec2 *)&p);
        p.x -= 8.0f;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont00Part);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale,
            nm->a, c.word, 16, 3);
        p.x += g_DefaultTextSize * (Text_MeasureExpanded((unsigned char *)nm->a, -1) + 1);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale,
            nm->b, c.word, 16, 3);
    }
    {
        const char *q = nm->c;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont04Part), (Vec2 *)&p);
        int n = Text_MeasureExpanded((unsigned char *)q, -1);
        p.x -= n * g_LayoutTextScale.x;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont04Part);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale, q,
            c.word, 16, 3);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon00Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon00Part);
        statusMenu->player.equipIcons[0].pos = p;
        SetFade(statusMenu->player.equipIcons[0], c.word);
        statusMenu->player.equippedMarks[0].pos = p;
        SetFade(statusMenu->player.equippedMarks[0], c.word);
    }
    EquipParam *it = (EquipParam *)Equip_GetSlot0();
    if (it) {
        Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont01Part,
            (const Vec2 *)&g_LayoutTextScale, it->name, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
        statusMenu->player.equippedMarks[0].flags &= ~g_SurfaceHidden;
    } else {
        Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont01Part,
            (const Vec2 *)&g_LayoutTextScale, g_EquipSlotEmptyText, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
        statusMenu->player.equippedMarks[0].flags |= g_SurfaceHidden;
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon01Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon01Part);
        statusMenu->player.equipIcons[1].pos = p;
        SetFade(statusMenu->player.equipIcons[1], c.word);
        statusMenu->player.equippedMarks[1].pos = p;
        SetFade(statusMenu->player.equippedMarks[1], c.word);
    }
    {
        EquipParam *it = (EquipParam *)Equip_GetSlot1();
        if (it) {
            Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont02Part,
                (const Vec2 *)&g_LayoutTextScale, it->name, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
            statusMenu->player.equippedMarks[1].flags &= ~g_SurfaceHidden;
        } else {
            Layout_DrawTextNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont02Part,
                (const Vec2 *)&g_LayoutTextScale, g_EquipSlotEmptyText, (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1,
                0);
            statusMenu->player.equippedMarks[1].flags |= g_SurfaceHidden;
        }
    }
    {
        Pos2W z;
        Pos2W p1(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), D_08A291A8), (Vec2 *)&p1);
        LayoutColor c1 = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), D_08A291A8);
        int n1 = t->paramPoints;
        p1.x -= (Number_CountDigits(n1) - 1) * g_SmallDigitWidth;
        p1.x += 8.0f;
        p1.y -= 2.0f;
        Number_Draw(&p1, n1, 2, 0, c1.word, 1, 15);
        Pos2W p2(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0101Part), (Vec2 *)&p2);
        LayoutColor c2 = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0101Part);
        int n2 = t->totalExp;
        p2.x -= (Number_CountDigits(n2) - 1) * g_SmallDigitWidth;
        p2.x += 8.0f;
        p2.y -= 2.0f;
        z = DigitSize();
        Number_DrawEx(g_StatusProfileDigitImages, (Vec2A *)&z, (Vec2A *)&p2, n2, 6, 0, c2.word, 1, 15, 0, 0);
        Pos2W p3(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0102Part), (Vec2 *)&p3);
        LayoutColor c3 = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0102Part);
        int n3 = t->nextExp;
        p3.x -= (Number_CountDigits(n3) - 1) * g_SmallDigitWidth;
        p3.x += 8.0f;
        p3.y -= 2.0f;
        z = DigitSize();
        Number_DrawEx(g_StatusProfileDigitImages, (Vec2A *)&z, (Vec2A *)&p3, n3, 4, 0, c3.word, 1, 15, 0, 0);
    }
    {
        if (!D_08A2E268) {
            D_08A2E268 = 1;
            D_08A2E270.x = 12.0f;
            D_08A2E270.y = 12.0f;
        }
        int m = t->masterMaxMp;
        int n = t->masterMp;
        Pos2W z;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0005Part), (Vec2 *)&p);
        p.x -= D_08A2E270.x * 2.0f;
        p.x -= 4.0f;
        p.y += 2.0f;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0005Part);
        z.x = 12.0f;
        z.y = 12.0f;
        Number_DrawEx(g_StatusDigitImages, (Vec2A *)&z, (Vec2A *)&p, n, 3, 0, c.word, 1, 15, 1, Shade(c));
        {
            Pos2W z;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
                Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileSharNo0004Part),
                (Vec2 *)&p);
            p.x -= D_08A2E270.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileSharNo0004Part);
            z.x = 12.0f;
            z.y = 12.0f;
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&z, (Vec2A *)&p, m, 3, 1, c.word, 1, 15, 1, Shade(c));
        }
    }
    int col;
    int best = -1;
    int cnt = ServantSkill_Count(0, 1);
    for (int i = 0; i < cnt; i++) {
        int id = ServantSkill_GetNth(i, 0);
        if (ChaData_Text0(id) && SkillData_Get04(id) == 3) {
            best = id;
            break;
        }
    }
    Pos2W a(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part), (Vec2 *)&a);
    Pos2W p1(a.x + 17.0f + g_LayoutTextOffsetY - 4.0f, a.y + 3.0f + D_08A2E264 - 8.0f);
    Pos2W p2(a.x + 35.0f + g_LayoutTextOffsetY, a.y + 4.0f + D_08A2E264);
    Pos2W p3(a.x + 35.0f + g_LayoutTextOffsetY, a.y + 24.0f + D_08A2E264);
    int n = statusMenu->column + statusMenu->row * 2;
    if (n >= 10)
        n = 9;
    Pos2W b(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileShar32x3200Part), (Vec2 *)&b);
    LayoutColor c =
        Layout_GetPartColorNamed((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileShar32x3200Part);
    TintColor w;
    w.word = -1;
    w.rgba[3] = c.rgba[3];
    int sel = -1;
    bool five = statusMenu->row == 5;
    if (five) {
        const char *t1 = ChaData_Text2(best);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p2, (const Vec2 *)&g_LayoutTextScale,
            t1, w.word, 16, 3);
        const char *t2 = ChaData_Text3(best);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p3, (const Vec2 *)&g_LayoutTextScale,
            t2, w.word, 16, 3);
        if (t1 || t2) {
            int res = Skill_GetIcon(best);
            Surface_SetResource((Surface *)&statusMenu->extra.surface370, res);
            statusMenu->extra.surface370.pos = p1;
            statusMenu->extra.surface370.flags &= ~g_SurfaceHidden;
        }
        sel = best;
    } else {
        int k = ServantSkill_Count(0, 1);
        if (Flag_Get(FLAG_SABER_SKILLS_OPEN) || Flag_Get(FLAG_ARCHER_SKILLS_OPEN) ||
            Flag_Get(FLAG_CASTER_SKILLS_OPEN) || Flag_Get(FLAG_GILGAMESH_SKILLS_OPEN))
            k--;
        if (n < k) {
            int id = ServantSkill_GetNth(n, 0);
            const char *t1 = ChaData_Text2(id);
            Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p2,
                (const Vec2 *)&g_LayoutTextScale, t1, w.word, 16, 3);
            const char *t2 = ChaData_Text3(id);
            Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p3,
                (const Vec2 *)&g_LayoutTextScale, t2, w.word, 16, 3);
            if (t1 || t2) {
                int res = Skill_GetIcon(id);
                Surface_SetResource((Surface *)&statusMenu->extra.surface370, res);
                statusMenu->extra.surface370.pos = p1;
                statusMenu->extra.surface370.flags &= ~g_SurfaceHidden;
            }
            sel = id;
        }
    }
    {
        Pos2W o;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part2), (Vec2 *)&p);
        o.x = 354.0f;
        o.y = 11.0f;
        p += o;
        statusMenu->extra.surface3C0.pos = p;
        statusMenu->extra.surface3C0.color = col = statusMenu->extra.surface370.color;
    }
    if (sel >= 0) {
        statusMenu->extra.surface3C0.flags &= ~g_SurfaceHidden;
        int v = SkillData_Get08(sel);
        Pos2W z;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&statusMenu->layout),
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part2), (Vec2 *)&p);
        z.x = 411.0f;
        z.y = 7.0f;
        p += z;
        p.x += g_SmallDigitWidth;
        p.y -= 2.0f;
        LayoutColor c;
        c.word = col;
        c.rgba[0] = 0xD8;
        c.rgba[1] = 0xF6;
        c.rgba[2] = 0x7E;
        z.x = 13.0f;
        z.y = D_089B85DC;
        int cc = c.word;
        Number_DrawEx(g_StatusProfileDigitImages2, (Vec2A *)&z, (Vec2A *)&p, v, 1, 1, cc, 1, 15, 0, 0);
    } else {
        statusMenu->extra.surface3C0.flags |= g_SurfaceHidden;
    }
}

struct T {
    unsigned char started;
};

struct S {
    char pad[0x14];
    T params;
};

inline bool Same(const T *a, const T *b)
{
    return a == b;
}

inline bool Diff(const T *a, const T *b)
{
    return !Same(a, b);
}

void StatusMenu_SetParam(void *oArg, const void *vArg)
{
    S *o = (S *)oArg;
    const T *v = (const T *)vArg;
    T *c = &o->params;
    if (Diff(v, c)) {
        signed char x = v->started;
        c->started = x;
    }
}

struct __attribute__((aligned(16))) PositionSurfacesView : Pos2W {
    PositionSurfacesView()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

inline void PositionSurfacesAlpha(Surface *surf, int c)
{
    int k = surf->color;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
    surf->flags |= g_SurfaceHidden;
}

inline void Alpha3(Surface *surf, int c)
{
    surf->flags |= g_SurfaceHidden;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((surf->color >> 16) & 0xFF) << 16) |
                  (((surf->color >> 8) & 0xFF) << 8) | (surf->color & 0xFF);
}

void StatusMenu_PositionSurfaces(StatusMenu *statusMenu)
{
    Layout *layout = (Layout *)&statusMenu->layout;
    PositionSurfacesView a;
    Layout_GetPartPos(
        layout, Layout_FindPart((Layout *)layout, g_StatusMenuPositionSurfacesShar32x3200Part), (Vec2 *)&a);
    LayoutColor c = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesShar32x3200Part);
    for (int i = 0; i < 10; i++)
        PositionSurfacesAlpha(&statusMenu->extra.rows[i], c.word);
    Alpha3(&statusMenu->extra.icon, c.word);
    Alpha3(&statusMenu->extra.surface370, c.word);
    Pos2W p;
    p.x = a.x + 36.0f + g_LayoutTextOffsetY;
    p.y = a.y + 129.0f;
    PositionSurfacesView q;
    Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, g_StatusMenuPositionSurfacesStBg01Part), (Vec2 *)&q);
    bool last = statusMenu->row == 5;
    PositionSurfacesView r;
    Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, g_StatusMenuPositionSurfacesSharCsr00Part), (Vec2 *)&r);
    if (!last) {
        Pos2W off;
        float x = statusMenu->column, y = statusMenu->row;
        off.x = x * 217.0f;
        off.y = y * 21.0f;
        (Pos2W &)r = Add(r, off);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 1);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 0);
    } else {
        r.y = p.y;
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 0);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 1);
    }
    Layout_SetAllPartOffsets(&statusMenu->indicator, (const Vec2 *)&r);
    MenuIndicator_Update(&statusMenu->indicator);
    SetAllPartAlpha(&statusMenu->indicator, c);
}

inline void Tint2(StatusMenu *statusMenu, LayoutColor c)
{
    for (int i = 0; i < statusMenu->indicator.partCount; i++)
        Layout_SetPartAlpha((Layout *)&statusMenu->indicator, i, c);
}

inline void Show(Surface *surf)
{
    surf->flags &= ~g_SurfaceHidden;
}

inline void Place(Surface *surf, Pos2W *position)
{
    surf->flags |= g_SurfaceHidden;
    *(Pos2W *)&surf->pos = *position;
    position->y += 21.0f;
}

void StatusMenu_DrawExtraProfile(StatusMenu *statusMenu)
{
    Pos2W p(0.0f, 0.0f);
    Layout *layout = (Layout *)&statusMenu->layout;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuExtraProfileShar32x3200Part), (Vec2 *)&p);
    LayoutColor c = Layout_GetPartColorNamed(layout, g_StatusMenuExtraProfileShar32x3200Part);
    LayoutColor white;
    white.word = -1;
    white.rgba[3] = c.rgba[3];
    LayoutColor sel;
    sel.rgba[0] = 13;
    sel.rgba[1] = 48;
    sel.rgba[2] = 72;
    sel.rgba[3] = c.rgba[3];
    Pos2W a(p.x + 37.0f, p.y + 2.0f);
    Pos2W t1(p.x + 56.0f, p.y + 4.0f + g_LayoutTextOffsetY);
    Pos2W b(p.x + 254.0f, p.y + 2.0f);
    Pos2W t2(p.x + 274.0f, p.y + 3.0f + g_LayoutTextOffsetY);
    for (int i = 0; i < 10; i++) {
        if ((i & 1) == 0)
            Place(&statusMenu->extra.rows[i], &a);
        else
            Place(&statusMenu->extra.rows[i], &b);
    }
    unsigned int cur = statusMenu->column + statusMenu->row * 2;
    int skill = -1;
    int row = 0;
    int count = ServantSkill_Count(0, 1);
    for (int i = 0; i < count; i++) {
        int id = ServantSkill_GetNth(i, 0);
        const char *name = ChaData_Text0(id);
        if (name) {
            if (SkillData_Get04(id) == 3) {
                skill = id;
            } else {
                Surface_SetResource((Surface *)&statusMenu->extra.rows[i], Skill_GetIcon(id));
                int k = white.word;
                if (i == cur)
                    k = sel.word;
                Show(&statusMenu->extra.rows[i]);
                statusMenu->extra.rows[i].Draw();
                if ((row & 1) == 0) {
                    Layout_DrawText(layout, (const Vec2 *)&t1, (const Vec2 *)&g_LayoutTextScale, name, k, 16, 3);
                    t1.y += 21.0f;
                } else {
                    Layout_DrawText(layout, (const Vec2 *)&t2, (const Vec2 *)&g_LayoutTextScale, name, k, 16, 3);
                    t2.y += 21.0f;
                }
                row++;
            }
        }
    }
    if (skill >= 0) {
        Pos2W q(0.0f, 0.0f);
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_StatusMenuExtraProfileShar32x3202Part), (Vec2 *)&q);
        Pos2W t(q.x + 46.0f, q.y + 15.0f);
        Pos2W u(q.x + 25.0f, q.y + 7.0f);
        const char *text = ChaData_Text1(skill);
        if (Text_HasRuby((char *)text) == 1)
            t.y += 4.0f;
        int on = statusMenu->row == 5;
        int k = white.word;
        if (on)
            k = sel.word;
        Layout_DrawFormattedText(layout, (const Vec2 *)&t, (const Vec2 *)&g_LayoutTextScale, text, 0x50, k, 16, 3);
        int res = Skill_GetIcon(skill);
        Surface_SetResource((Surface *)&statusMenu->extra.icon, res);
        statusMenu->extra.icon.flags &= ~g_SurfaceHidden;
        statusMenu->extra.icon.pos = u;
    }
    LayoutColor g = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesSharCsr00Part);
    Tint2(statusMenu, g);
    MenuIndicator_Draw((Layout *)&statusMenu->indicator);
}
