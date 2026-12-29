#include "game/array_funcs.h"
#include "game/status_menu.h"
#include "game/chara_assets_funcs.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/gauge_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/status_menu_funcs.h"
#include "game/status_menu_globals.h"
#include "game/status_menu_state_funcs.h"
#include "game/surface_funcs.h"
#include "game/surface_setup.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern const char *g_StatusMenuStaChaL00Part;
extern const char *g_StatusMenuStaChaS00Part;
extern const char *g_StatusMenuStaChaL02Part;
extern const char *g_StatusMenuStaChaS02Part;
extern const char *g_StatusMenuSharCsr00Part;
extern const char *g_StatusMenuShar32x3201Part;
void Vfpu_Vec2Add(Vec2WA *, Vec2WA *, Vec2WA *);
extern StateOf<StatusMenuParams> *StatusMenuState_Ctor(StateOf<StatusMenuParams> *s);
extern const char *g_StatusMenuParts[24];
extern const char *g_StatusMenuStCls00Part;
extern const char *g_StatusMenuStPointPart;
extern const char *g_StatusMenuStAbiPart;
extern const char *g_StatusMenuStRank08Part;
extern const char *g_StatusMenuStRankBgPart;
extern int D_08A2E280;
extern Pos2W D_08A2E290;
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
extern ScreenStateFunc D_089BB118;
extern const ScreenStateFunc StatusMenu_UpdateOpen_method, StatusMenu_UpdateMain_method, StatusMenu_UpdateClose_method,
    StatusMenu_LoadPack_method, StatusMenu_LoadAssets_method, StatusMenu_Unload_method, StatusMenu_ReleasePack_method,
    StatusMenu_Finish_method;
extern char s_pack_statusmenu[1], s_interface_status_msg_bin[1], s_interface_status_0000_dat[1],
    s_interface_status_0000_mob[1], s_interface_status_0000_txb[1], s_pack_statusmenu_pak[];
extern const char s_st_class[1];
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
    unsigned char l0;
    if (g_StatusMenu != 0) {
        l0 = 1;
        StatusMenu_SetParam(((char *)g_StatusMenu + 3980), (&l0));
    }
}

int StatusMenu_IsDone(void)
{
    return (*(unsigned int *)&g_StatusMenu) < 1;
}

int StatusMenu_IsReady(void)
{
    if ((*(int *)&g_StatusMenu) == 0) {
        return 0;
    }
    int result = StatusMenu_IsState((ScreenState *)((*(int *)&g_StatusMenu) + 3980), StatusMenu_UpdateOpen_method);
    return result;
}

inline Vec2WA Add(Vec2WA &a, Vec2WA &b)
{
    Vec2WA r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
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
            Vec2WA pos;
            pos.x = 0;
            pos.y = 0;
            Layout_GetPartPos(
                &menu->layout, (int)(void *)Layout_FindPart(&menu->layout, g_StatusMenuSharCsr00Part), (Vec2 *)&pos);
            Vec2WA off;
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

void StatusMenu_Draw(int menu)
{
    int temp_s1;

    Layout_Draw((Layout *)(menu + 0x50));
    temp_s1 = menu + 0xF8C;
    if ((StatusMenu_IsState((ScreenState *)temp_s1, StatusMenu_UpdateOpen_method) != 0) ||
        (StatusMenu_IsState((ScreenState *)temp_s1, StatusMenu_UpdateMain_method) != 0) ||
        (StatusMenu_IsState((ScreenState *)temp_s1, StatusMenu_UpdateClose_method) != 0)) {
        StatusMenu_DrawProfile((StatusMenu *)menu);
        StatusMenu_DrawServantProfile((void *)menu);
        StatusMenu_DrawExtraProfile((StatusMenu *)menu);
        StatusMenu_DrawPlayerPanel((StatusMenuPanel *)(menu + 0xB0));
        StatusMenu_DrawServantPanel((Board *)(menu + 0x360));
        StatusMenu_DrawExtraPanel((void *)(menu + 0xB10));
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
    StatusMenu *t = (StatusMenu *)s;
    t->finished = 0;
    t->page = -1;
    t->shownPage = -1;
    t->skillsOpen = -1;
    int x = 0;
    t->column = x;
    int y = 0;
    t->row = y;
    Task_AddChild((Task *)g_RootTask, (Task *)s);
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
        if (!LayoutRes_Load(s_interface_status_0000_dat, 0x407, (void *)1) ||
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
extern PartFlag D_089BAF1C[18];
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
            Layout_SetPartNamed(layout, (const char *)D_089BAF1C[i].part, D_089BAF1C[i].flag);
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
    StatusMenu *o = (StatusMenu *)oArg;
    switch (o->state.phase) {
    case 0: {
        int m = 6;
        if (o->page == 0)
            m = 5;
        Layout_PlayMotion(&o->layout, m, 0, 0);
    }
        StatusMenu_SetPhase((ScreenState *)&o->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->layout))
            StatusMenu_SetState((ScreenState *)&o->state, StatusMenu_Unload_method, 0);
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
    Gauge_Draw((Gauge *)&panel->left);
    Gauge_Draw((Gauge *)&panel->right);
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
    Gauge_Draw((Gauge *)&board->left);
    Gauge_Draw((Gauge *)&board->right);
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

struct Surf {
    V pos;
    char p[0x10];
    int color;
    char q[0x2C];
};

inline void Alpha(Surf *surf, int c)
{
    int k = surf->color;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
}

void StatusMenu_UpdateServantPanel(StatusMenu *statusMenu)
{
    StatusMenu *s = (StatusMenu *)statusMenu;
    int id = -1;
    Layout *layout = (Layout *)((char *)&s->layout);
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
        (*(V *)&s->servant.frames[i]) = a;
        Alpha((Surf *)&s->servant.frames[i], ca.word);
        a.y += 22.0f;
        (*(V *)&s->servant.statIcons[i]) = b;
        Alpha((Surf *)&s->servant.statIcons[i], cb.word);
        b.y += 22.0f;
        (*(V *)&s->servant.ranks[i]) = c;
        Alpha((Surf *)&s->servant.ranks[i], cc.word);
        c.y += 22.0f;
        (*(V *)&s->servant.bars[i]) = d;
        Alpha((Surf *)&s->servant.bars[i], cd.word);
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
    if (!D_08A2E280) {
        D_08A2E280 = 1;
        D_08A2E290.x = 12.0f;
        D_08A2E290.y = 12.0f;
    }
    {
        int now = para->hp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
                Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuSharNo0001Part), (Vec2 *)&p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0001Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, now, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
                Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuSharNo0010Part), (Vec2 *)&p);
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0010Part);
            drawServantProfile->servant.slashes[0].pos = p;
            drawServantProfile->servant.slashes[0].color = c.word;
        }
        int max = para->maxHp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
                Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuSharNo0000Part), (Vec2 *)&p);
            p.x -= D_08A2E290.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0000Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, max, 3, 1, c.word, 1, 15, 1, Shade(c));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
            Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuStHpGage00Part), (Vec2 *)&p);
        LayoutColor c =
            Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuStHpGage00Part);
        Gauge_SetPos((Gauge *)((char *)&drawServantProfile->servant.hpGauge), &p);
        Gauge_SetColor((Gauge *)((char *)&drawServantProfile->servant.hpGauge), c.word);
        float r;
        if (max <= 0)
            r = 0.0f;
        else
            r = (float)now / max;
        Gauge_SetRate((Gauge *)((char *)&drawServantProfile->servant.hpGauge), r);
    }
    {
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
                Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuSharNo0011Part), (Vec2 *)&p);
            drawServantProfile->servant.slashes[1].pos = p;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0011Part);
            drawServantProfile->servant.slashes[1].color = c.word;
        }
        int now = para->mp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
                Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuSharNo0003Part), (Vec2 *)&p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0003Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, now, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        int max = para->maxMp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
                Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuSharNo0002Part), (Vec2 *)&p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor c =
                Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuSharNo0002Part);
            Number_DrawEx(
                g_StatusDigitImages, (Vec2A *)&D_08A2E290, (Vec2A *)&p, max, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
            Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuStMpGage00Part), (Vec2 *)&p);
        LayoutColor c =
            Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuStMpGage00Part);
        Gauge_SetPos((Gauge *)((char *)&drawServantProfile->servant.mpGauge), &p);
        Gauge_SetColor((Gauge *)((char *)&drawServantProfile->servant.mpGauge), c.word);
        float r;
        if (max <= 0)
            r = 0.0f;
        else
            r = (float)now / max;
        Gauge_SetRate((Gauge *)((char *)&drawServantProfile->servant.mpGauge), r);
    }
    {
        unsigned int k = Rank(para->strength);
        Surface_SetResource((Surface *)&drawServantProfile->servant.ranks[0], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->endurance);
        Surface_SetResource((Surface *)&drawServantProfile->servant.ranks[1], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->agility);
        Surface_SetResource((Surface *)&drawServantProfile->servant.ranks[2], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->magic);
        Surface_SetResource((Surface *)&drawServantProfile->servant.ranks[3], g_RankImages[k]);
    }
    {
        unsigned int k = Rank(para->luck);
        Surface_SetResource((Surface *)&drawServantProfile->servant.ranks[4], g_RankImages[k]);
    }
    {
        Pos2W u;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
            Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuStNo00Part), (Vec2 *)&p);
        p.y += 2.0f;
        LayoutColor c =
            Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuStNo00Part);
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
        Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
            Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuIcon03Part), (Vec2 *)&p);
        LayoutColor c =
            Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuIcon03Part);
        drawServantProfile->servant.skillIcon.pos = p;
        SetA(&drawServantProfile->servant.skillIcon, c.word);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&drawServantProfile->layout),
            Layout_FindPart(((char *)&drawServantProfile->layout), (int)g_StatusMenuFont03Part), (Vec2 *)&p);
        LayoutColor c =
            Layout_GetPartColorNamed((Layout *)((char *)&drawServantProfile->layout), g_StatusMenuFont03Part);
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
            Layout_DrawText((Layout *)((char *)&drawServantProfile->layout), (const Vec2 *)&p,
                (const Vec2 *)((Pos2W *)&g_LayoutTextScale), text, c.word, 16, 3);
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
    *((int *)(((signed char *)(&g_StatusMenuText)) + 4)) = (*((int *)(((signed char *)(&g_StatusMenuText)) + 0)) = 0);
}

extern "C" {
StateOf<StatusMenuParams> *StatusMenuState_Ctor(StateOf<StatusMenuParams> *s)
{
    s->state.current = D_089BB118;
    s->state.previous = D_089BB118;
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
        (((StatusMenu *)statusMenu)->**((const Fn *)f))();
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
