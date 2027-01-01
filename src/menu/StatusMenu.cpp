#include "game/byte_order.h"
#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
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

#ifdef CCC_PORT
#include "../../port/compat/menu_pointer.h"
#include "wide.h"
#endif

extern "C" {
extern REF(const char) g_StatusMenuStaChaL00Part;
extern REF(const char) g_StatusMenuStaChaS00Part;
extern REF(const char) g_StatusMenuStaChaL02Part;
extern REF(const char) g_StatusMenuStaChaS02Part;
extern REF(const char) g_StatusMenuSharCsr00Part;
extern REF(const char) g_StatusMenuShar32x3201Part;
extern StateOf<StatusMenuParams> *StatusMenuState_Ctor(StateOf<StatusMenuParams> *s);
extern REF(const char) g_StatusMenuParts[24];
extern REF(const char) g_StatusMenuStCls00Part;
extern REF(const char) g_StatusMenuStPointPart;
extern REF(const char) g_StatusMenuStAbiPart;
extern REF(const char) g_StatusMenuStRank08Part;
extern REF(const char) g_StatusMenuStRankBgPart;
extern int g_StatusServantTextSizeReady;
extern Pos2W g_StatusServantTextSize;
extern int g_RankImages[9];
extern int g_ServantClassImages[UNSIZED];
extern REF(const char) g_StatusMenuStHpGage00Part;
extern REF(const char) g_StatusMenuSharNo0001Part;
extern REF(const char) g_StatusMenuSharNo0010Part;
extern REF(const char) g_StatusMenuSharNo0000Part;
extern REF(const char) g_StatusMenuStMpGage00Part;
extern REF(const char) g_StatusMenuSharNo0011Part;
extern REF(const char) g_StatusMenuSharNo0003Part;
extern REF(const char) g_StatusMenuSharNo0002Part;
extern REF(const char) g_StatusMenuStNo00Part;
extern REF(const char) g_StatusMenuIcon03Part;
extern REF(const char) g_StatusMenuFont03Part;
extern REF(const char) g_StatusMenuPlayerPanelSharNo0004Part;
extern REF(const char) g_StatusMenuStHpGage01Part;
extern REF(const char) g_StatusMenuShar32x3212Part;
extern REF(const char) g_StatusMenuSharNo0501Part;
extern REF(const char) g_StatusMenuSharNo0500Part;
extern int g_StatusRoundDigitImages[10];
extern int g_StatusProfileLineHeightReady;
extern int D_08A2E268;
extern float D_08A2E264;
extern Pos2W D_08A2E270;
extern int g_StatusProfileDigitImages[UNSIZED];
extern int g_StatusProfileDigitImages2[UNSIZED];
extern REF(const char) g_StatusMenuProfileStBg01Part;
extern REF(const char) g_StatusMenuProfileShar32x3200Part;
extern REF(const char) g_StatusMenuFont00Part;
extern REF(const char) g_StatusMenuFont04Part;
extern REF(const char) g_StatusMenuIcon00Part;
extern REF(const char) g_StatusMenuFont01Part;
extern REF(const char) g_StatusMenuIcon01Part;
extern REF(const char) g_StatusMenuFont02Part;
extern REF(const char) D_08A291A8;
extern REF(const char) g_StatusMenuSharNo0101Part;
extern REF(const char) g_StatusMenuSharNo0102Part;
extern REF(const char) g_StatusMenuSharNo0005Part;
extern REF(const char) g_StatusMenuProfileSharNo0004Part;
extern REF(const char) g_StatusMenuProfileStBg01Part2;
extern REF(const char) g_StatusMenuPositionSurfacesShar32x3200Part;
extern REF(const char) g_StatusMenuPositionSurfacesStBg01Part;
extern REF(const char) g_StatusMenuPositionSurfacesShar32x3201Part;
extern REF(const char) g_StatusMenuPositionSurfacesShar32x3202Part;
extern REF(const char) g_StatusMenuExtraProfileShar32x3200Part;
extern REF(const char) g_StatusMenuExtraProfileShar32x3202Part;
extern ScreenStateFunc StatusMenu_NoState_method;
extern const ScreenStateFunc StatusMenu_UpdateOpen_method, StatusMenu_UpdateMain_method, StatusMenu_UpdateClose_method,
    StatusMenu_LoadPack_method, StatusMenu_LoadAssets_method, StatusMenu_Unload_method, StatusMenu_ReleasePack_method,
    StatusMenu_Finish_method;
extern char s_pack_statusmenu[UNSIZED], s_interface_status_msg_bin[UNSIZED], s_interface_status_0000_dat[UNSIZED],
    s_interface_status_0000_mob[UNSIZED], s_interface_status_0000_txb[UNSIZED], s_pack_statusmenu_pak[];
extern const char s_st_class[UNSIZED], s_st_hp_01[UNSIZED], s_shar_no_00_12[UNSIZED];
}

bool StatusMenu_Open(void)
{
    if (!g_StatusMenu) {
        g_StatusMenuText.data = 0;
        g_StatusMenuText.size = 0;
        struct StatusMenu *menu = 0;
        struct StatusMenu *created = (struct StatusMenu *)Mem_New(0xFC0);
        if (created) {
            StatusMenu_Ctor((char *)created);
            menu = created;
        }
        g_StatusMenu = menu;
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
        StatusMenu_SetParam(&g_StatusMenu->state, &started);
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

inline Pos2W Add(Pos2W &pos, Pos2W &b)
{
    return Vfpu_Vec2Add(&pos, &b);
}

void StatusMenu_Update(StatusMenu *menu)
{
    StatusMenu_CallState(&menu->state, menu);
    if (StatusMenu_IsState(&menu->state, StatusMenu_UpdateOpen_method) ||
        StatusMenu_IsState(&menu->state, StatusMenu_UpdateMain_method) ||
        StatusMenu_IsState(&menu->state, StatusMenu_UpdateClose_method)) {
        bool hide;
        if (CharaAssets_IsLoaded()) {
            int playerImage = CharaAssets_GetPlayerImage();
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaL00Part, playerImage);
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaS00Part, playerImage);
            int partnerImage = CharaAssets_GetPartnerImage();
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaL02Part, partnerImage);
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaS02Part, partnerImage);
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
                &menu->layout, (Addr)(void *)Layout_FindPart(&menu->layout, g_StatusMenuSharCsr00Part), (Vec2 *)&pos);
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
#ifdef CCC_PORT
    WidePlace page(LABEL_MENU);
#endif
    Layout_Draw(&menu->layout);
    ScreenState *state = &menu->state;
    if (StatusMenu_IsState(state, StatusMenu_UpdateOpen_method) ||
        StatusMenu_IsState(state, StatusMenu_UpdateMain_method) ||
        StatusMenu_IsState(state, StatusMenu_UpdateClose_method)) {
        StatusMenu_DrawProfile(menu);
        StatusMenu_DrawServantProfile(menu);
        StatusMenu_DrawExtraProfile(menu);
        StatusMenu_DrawPlayerPanel(&menu->player);
        StatusMenu_DrawServantPanel(&menu->servant);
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

void StatusMenu_Dtor(StatusMenu *menu, unsigned int mode)
{
    if (menu) {
        menu->vtable = &StatusMenu_vtable;
        StatusMenuState_Dtor(&menu->state, 2);
        FileBuf_Dtor((Addr)&menu->text, 2);
        Layout_Dtor(&menu->indicator, 2);
        StatusExtraPanel *extra = &menu->extra;
        StatusServantPanel *servant = &menu->servant;
        StatusPlayerPanel *player = &menu->player;
        if (extra) {
            Surface_Dtor(&menu->extra.surface3C0, 2);
            Surface_Dtor(&menu->extra.surface370, 2);
            Surface_Dtor(&menu->extra.icon, 2);
            __vec_delete(menu->extra.rows, 10, sizeof(Surface), Surface_Dtor, 0, 0);
        }
        if (servant) {
            Gauge_Dtor((Addr)&menu->servant.mpGauge, 2);
            Gauge_Dtor((Addr)&menu->servant.hpGauge, 2);
            Surface_Dtor(&menu->servant.skillIcon, 2);
            __vec_delete(menu->servant.slashes, 2, sizeof(Surface), Surface_Dtor, 0, 0);
            __vec_delete(menu->servant.bars, 5, sizeof(Surface), Surface_Dtor, 0, 0);
            __vec_delete(menu->servant.ranks, 5, sizeof(Surface), Surface_Dtor, 0, 0);
            __vec_delete(menu->servant.statIcons, 5, sizeof(Surface), Surface_Dtor, 0, 0);
            __vec_delete(menu->servant.frames, 5, sizeof(Surface), Surface_Dtor, 0, 0);
        }
        if (player) {
            Gauge_Dtor((Addr)&menu->player.mpGauge, 2);
            Gauge_Dtor((Addr)&menu->player.hpGauge, 2);
            __vec_delete(menu->player.equippedMarks, 2, sizeof(Surface), Surface_Dtor, 0, 0);
            __vec_delete(menu->player.equipIcons, 2, sizeof(Surface), Surface_Dtor, 0, 0);
            Surface_Dtor(&menu->player.slash, 2);
            __vec_delete(menu->player.bars, 2, sizeof(Surface), Surface_Dtor, 0, 0);
        }
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (mode & 1)
            Mem_Free(menu);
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
                (Addr)s_interface_status_msg_bin, (FileRef *)&g_StatusMenuText.data, (Addr)&g_StatusMenuText.size)) {
            StatusMenu_SetState(&menu->state, StatusMenu_Unload_method, 0);
        } else {
            FileRef_Set(
                (PopupDialog *)((AssetBuffer *)&menu->text), (Addr)g_StatusMenuText.data, g_StatusMenuText.size);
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

void StatusMenu_UpdateOpen(StatusMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        unsigned char *isStarted = &menu->params.started.v;
        if (*isStarted == 1)
            StatusMenu_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x407, 0x407, 0x136, 1, 1);
        for (unsigned int i = 0; i < 18; i++)
            Layout_SetPartNamed(
                layout, (const char *)AS_POINTER(g_StatusMenuPartImages[i].part), g_StatusMenuPartImages[i].flag);
        for (unsigned int i = 0; i < 24; i++)
            Layout_ShowPartNamed(layout, g_StatusMenuParts[i], 0);
        StatusMenu_SetupSurfaces((StatusMenu *)&menu->player);
        StatusMenu_SetupServantSurfaces(&menu->servant);
        StatusMenu_SetupExtraSurfaces((Surface *)&menu->extra);
        MenuIndicator_Init(&menu->indicator);
        Layout_PlayMotion(layout, 4, 0, 0);
        StatusMenu_SetPhase(&menu->state, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&menu->layout) == 1) {
            menu->page = 0;
            menu->shownPage = 0;
            menu->skillsOpen = 0;
            StatusMenu_SetState(&menu->state, StatusMenu_UpdateMain_method, 0);
        }
        break;
    }
}

void StatusMenu_UpdateClose(StatusMenu *statusMenu)
{
    switch (statusMenu->state.phase) {
    case 0: {
        int motion = 6;
        if (statusMenu->page == 0)
            motion = 5;
        Layout_PlayMotion(&statusMenu->layout, motion, 0, 0);
    }
        StatusMenu_SetPhase(&statusMenu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&statusMenu->layout))
            StatusMenu_SetState(&statusMenu->state, StatusMenu_Unload_method, 0);
        break;
    }
}

void StatusMenu_Unload(StatusMenu *menu)
{
    CharaAssets_Free();
    StatusMenu_ReleaseGauges(&menu->player);
    StatusMenu_ReleaseServantGauges(&menu->servant);
    StatusMenu_ReleaseExtraPanel((Addr)&menu->extra);
    MenuIndicator_Release(&menu->indicator);
    Layout_Release(&menu->layout);
    FileRef_Free((FileRef *)&g_StatusMenuText);
    TexBank_Free(0x136);
    ResTable_Remove(0x407);
    LayoutRes_Unload(0x407);
    StatusMenu_SetState(&menu->state, StatusMenu_ReleasePack_method, 0);
}

void StatusMenu_ReleasePack(StatusMenu *menu)
{
    Pak_Release((Addr)(&s_pack_statusmenu_pak));
    StatusMenu_SetState(&menu->state, StatusMenu_Finish_method, 0);
}

void StatusMenu_Finish(StatusMenu *menu)
{
    menu->finished = 1;
}

void StatusMenu_ReleaseGauges(StatusPlayerPanel *panel)
{
    Gauge_Release(&panel->mpGauge);
    Gauge_Release(&panel->hpGauge);
}

void StatusMenu_DrawPlayerPanel(StatusPlayerPanel *panel)
{
    for (int i = 0; i < 2; i++)
        panel->bars[i].Draw();
    Surface_Draw(&panel->slash);
    for (int i = 0; i < 2; i++)
        panel->equipIcons[i].Draw();
    for (int i = 0; i < 2; i++)
        panel->equippedMarks[i].Draw();
    Gauge_Draw(&panel->hpGauge);
    Gauge_Draw(&panel->mpGauge);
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
    Gauge_Release(&panel->mpGauge);
    Gauge_Release(&panel->hpGauge);
}

void StatusMenu_DrawServantPanel(StatusServantPanel *panel)
{
    for (int i = 0; i < 5; i++) {
        panel->frames[i].Draw();
        panel->statIcons[i].Draw();
        panel->ranks[i].Draw();
        panel->bars[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        panel->slashes[i].Draw();
    Surface_Draw(&panel->skillIcon);
    Gauge_Draw(&panel->hpGauge);
    Gauge_Draw(&panel->mpGauge);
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

void StatusMenu_ReleaseExtraPanel(Addr unused)
{
}

void StatusMenu_DrawExtraPanel(StatusExtraPanel *panel)
{
    Surface_Draw(&panel->icon);
    Surface_Draw(&panel->surface370);
    Surface_Draw(&panel->surface3C0);
    for (int i = 0; i < 10; i++)
        panel->rows[i].Draw();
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
#ifdef CCC_PORT
            static const MenuGrid grid = {24.0f, 65.0f, 216.0f, 21.0f, 2, 5, 0, 0};
            MenuPointer_ReportGrid(&grid, menu->column, menu->row);
#endif
            if (MenuInput_IsLeftRightShoulderPressed(0)) {
                if ((&menu->row)[0] < 5) {
                    Se_Play(SE_CURSOR);
                    menu->column = menu->column == 0;
                }
            } else
                MenuInput_SelectUpDown(&menu->row, 5, 0, 1);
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
    int color = surf->color;
    surf->color =
        (((c >> 24) & 0xFF) << 24) | (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) | (color & 0xFF);
}

void StatusMenu_UpdateServantPanel(StatusMenu *statusMenu)
{
    StatusMenu *menu = statusMenu;
    int classImage = -1;
    Layout *layout = &menu->layout;
    switch (g_Save.servantId) {
    case CHARA_SABER:
        classImage = 0x136001C;
        break;
    case CHARA_ARCHER:
        classImage = 0x136001D;
        break;
    case CHARA_CASTER:
        classImage = 0x136001E;
        break;
    case CHARA_GILGAMESH:
        classImage = 0x1360051;
        Layout_SetPartNamed(layout, s_st_class, 0x136004C);
        break;
    case CHARA_ELIZABETH_PARTNER:
        classImage = 0x1360052;
        break;
    }
    Layout_SetPartNamed(layout, g_StatusMenuStCls00Part, classImage);
    V framePos;
    Layout_ReadPartPos(layout, g_StatusMenuStPointPart, framePos);
    LayoutColor frameColor = Layout_GetPartColorNamed(layout, g_StatusMenuStPointPart);
    V statPos;
    Layout_ReadPartPos(layout, g_StatusMenuStAbiPart, statPos);
    LayoutColor statColor = Layout_GetPartColorNamed(layout, g_StatusMenuStAbiPart);
    V rankPos;
    Layout_ReadPartPos(layout, g_StatusMenuStRank08Part, rankPos);
    LayoutColor rankColor = Layout_GetPartColorNamed(layout, g_StatusMenuStRank08Part);
    V barPos;
    Layout_ReadPartPos(layout, g_StatusMenuStRankBgPart, barPos);
    LayoutColor barColor = Layout_GetPartColorNamed(layout, g_StatusMenuStRankBgPart);
    for (int i = 0; i < 5; i++) {
        (*(V *)&menu->servant.frames[i]) = framePos;
        Alpha(&menu->servant.frames[i], frameColor.word);
        framePos.y += 22.0f;
        (*(V *)&menu->servant.statIcons[i]) = statPos;
        Alpha(&menu->servant.statIcons[i], statColor.word);
        statPos.y += 22.0f;
        (*(V *)&menu->servant.ranks[i]) = rankPos;
        Alpha(&menu->servant.ranks[i], rankColor.word);
        rankPos.y += 22.0f;
        (*(V *)&menu->servant.bars[i]) = barPos;
        Alpha(&menu->servant.bars[i], barColor.word);
        barPos.y += 22.0f;
    }
}

struct Para {
    char p[0x48];
    int maxHp, maxMp, hp, mp, strength, endurance, agility, magic;
    short luck;
};

inline int Shade(LayoutColor &color)
{
    return color.rgba[1] << 8 | color.rgba[0] | color.rgba[2] << 16 |
           (color.rgba[3] < 0x96 ? color.rgba[3] << 24 : 0x96000000);
}

inline unsigned int Clamp(int value, unsigned int low, unsigned int high)
{
    bool below = value < (int)low;
    unsigned int result;
    if (below)
        result = low;
    else {
        result = high;
        result = result < (unsigned int)value ? result : value;
    }
    return result;
}

inline unsigned int RankOf(int value)
{
    return Clamp(EnemyId_GetBand(value), 0, 8);
}

inline void SetAlphaOf(Surface *surface, int source)
{
    int color = surface->color;
    surface->color = (((source >> 24) & 0xFF) << 24) | (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) |
                     (color & 0xFF);
}

static inline void DrawOutfitName(StatusMenu *menu, Save *save)
{
    Pos2W pos(0.0f, 0.0f);
    Layout_ReadPartPos(&menu->layout, g_StatusMenuFont03Part, pos);
    LayoutColor partColor = Layout_GetPartColorNamed(&menu->layout, g_StatusMenuFont03Part);
    partColor.rgba[0] = 0xF0;
    partColor.rgba[1] = 0xF0;
    partColor.rgba[2] = 0xF0;
    int textId = -1;
    if (menu->shownPage == 0) {
        switch (save->playerId) {
        case 0:
            textId = save->playerOutfit + 0x64;
            break;
        case 1:
            textId = save->playerOutfit + 0x68;
            break;
        }
    } else if (menu->shownPage == 1) {
        switch (save->servantId) {
        case CHARA_SABER:
            textId = save->servantCostume;
            break;
        case CHARA_ARCHER:
            textId = save->servantCostume + 5;
            break;
        case CHARA_CASTER:
            textId = save->servantCostume + 10;
            break;
        case CHARA_GILGAMESH:
            textId = save->servantCostume + 15;
            break;
        case CHARA_ELIZABETH_PARTNER:
            textId = 20;
            break;
        }
    }
    const char *text = (const char *)Chunk_Find(&menu->text, textId);
    if (text)
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)((Pos2W *)&g_LayoutTextScale), text,
            partColor.word, 16, 3);
}

static inline void DrawServantRanks(
    Para *params, Pos2W &pos, const LayoutColor &color, const LayoutColor &shadow, Pos2W &size)
{
    pos.x -= size.x * 1.5f;
    Number_DrawEx(
        g_ServantClassImages, (Vec2A *)&size, (Vec2A *)&pos, params->strength, 2, 0, color.word, 1, 15, 1, shadow.word);
    pos.y += 22.0f;
    Number_DrawEx(g_ServantClassImages, (Vec2A *)&size, (Vec2A *)&pos, params->endurance, 2, 0, color.word, 1, 15, 1,
        shadow.word);
    pos.y += 22.0f;
    Number_DrawEx(
        g_ServantClassImages, (Vec2A *)&size, (Vec2A *)&pos, params->agility, 2, 0, color.word, 1, 15, 1, shadow.word);
    pos.y += 22.0f;
    Number_DrawEx(
        g_ServantClassImages, (Vec2A *)&size, (Vec2A *)&pos, params->magic, 2, 0, color.word, 1, 15, 1, shadow.word);
    pos.y += 22.0f;
    Number_DrawEx(
        g_ServantClassImages, (Vec2A *)&size, (Vec2A *)&pos, params->luck, 2, 0, color.word, 1, 15, 1, shadow.word);
    pos.y += 22.0f;
}

static inline void SetRank(StatusMenu *menu, int stat, int value)
{
    unsigned int rank = RankOf(value);
    Surface_SetResource(&menu->servant.ranks[stat], g_RankImages[rank]);
}

static inline void SetGauge(Gauge *gauge, Pos2W &pos, LayoutColor &color, int now, int max)
{
    Gauge_SetPos(gauge, &pos);
    Gauge_SetColor(gauge, color.word);
    float rate;
    if (max <= 0)
        rate = 0.0f;
    else
        rate = (float)now / max;
    Gauge_SetRate(gauge, rate);
}

static inline void PlaceSlash(StatusMenu *menu, int i, const char *const &part, Pos2W &pos, LayoutColor &color)
{
    Layout_ReadPartPos(&menu->layout, part, pos);
    color = Layout_GetPartColorNamed(&menu->layout, part);
    menu->servant.slashes[i].pos = pos;
    menu->servant.slashes[i].color = color.word;
}

static inline void LimitAlpha(LayoutColor &color)
{
    if (color.rgba[3] > 0x96)
        color.rgba[3] = 0x96;
}

static inline void InitServantTextSize()
{
    if (!g_StatusServantTextSizeReady) {
        g_StatusServantTextSizeReady = 1;
        g_StatusServantTextSize.x = 12.0f;
        g_StatusServantTextSize.y = 12.0f;
    }
}

void StatusMenu_DrawServantProfile(void *menu)
{
    StatusMenu *drawServantProfile = (StatusMenu *)menu;
    Save *save = &g_Save;
    StatusMenu_GetServantTextId(menu, save->servantId, save->servantCostume);
    Para *para = (Para *)&save->servantParam;
    InitServantTextSize();
    {
        int now = para->hp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuSharNo0001Part, p);
            p.y += 2.0f;
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0001Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, now, 3, 0, color.word, 1,
                15, 1, Shade(color));
        }
        {
            Pos2W p(0.0f, 0.0f);
            LayoutColor color;
            PlaceSlash(drawServantProfile, 0, g_StatusMenuSharNo0010Part, p, color);
        }
        int max = para->maxHp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuSharNo0000Part, p);
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0000Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, max, 3, 1, color.word, 1,
                15, 1, Shade(color));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuStHpGage00Part, p);
        LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuStHpGage00Part);
        SetGauge(&drawServantProfile->servant.hpGauge, p, color, now, max);
    }
    {
        {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuSharNo0011Part, p);
            drawServantProfile->servant.slashes[1].pos = p;
            LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0011Part);
            drawServantProfile->servant.slashes[1].color = color.word;
        }
        int now = para->mp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuSharNo0003Part, p);
            p.y += 2.0f;
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0003Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, now, 3, 0, color.word, 1,
                15, 1, Shade(color));
        }
        int max = para->maxMp;
        {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuSharNo0002Part, p);
            p.y += 2.0f;
            p.x -= g_StatusServantTextSize.x * 2.0f;
            p.x -= 4.0f;
            LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuSharNo0002Part);
            Number_DrawEx(g_StatusDigitImages, (Vec2A *)&g_StatusServantTextSize, (Vec2A *)&p, max, 3, 0, color.word, 1,
                15, 1, Shade(color));
        }
        Pos2W p(0.0f, 0.0f);
        Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuStMpGage00Part, p);
        LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuStMpGage00Part);
        SetGauge(&drawServantProfile->servant.mpGauge, p, color, now, max);
    }
    SetRank(drawServantProfile, 0, para->strength);
    SetRank(drawServantProfile, 1, para->endurance);
    SetRank(drawServantProfile, 2, para->agility);
    SetRank(drawServantProfile, 3, para->magic);
    SetRank(drawServantProfile, 4, para->luck);
    {
        Pos2W u;
        Pos2W p(0.0f, 0.0f);
        Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuStNo00Part, p);
        p.y += 2.0f;
        LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuStNo00Part);
        LayoutColor d = color;
        LimitAlpha(d);
        Pos2W z(12.0f, 12.0f);
        DrawServantRanks(para, p, color, d, z);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_ReadPartPos(&drawServantProfile->layout, g_StatusMenuIcon03Part, p);
        LayoutColor color = Layout_GetPartColorNamed(&drawServantProfile->layout, g_StatusMenuIcon03Part);
        drawServantProfile->servant.skillIcon.pos = p;
        SetAlphaOf(&drawServantProfile->servant.skillIcon, color.word);
    }
    DrawOutfitName(drawServantProfile, save);
}

int StatusMenu_GetServantTextId(void *menu, int servantId, int costume)
{
    switch (servantId) {
    case CHARA_SABER:
        switch (costume) {
        case 0:
            return 0x28;
        case 1:
            return 0x29;
        case 2:
            return 0x2A;
        case 3:
            return 0x2B;
        case 4:
            return 0x2C;
        }
        break;
    case CHARA_ARCHER:
        switch (costume) {
        case 0:
            return 0x2E;
        case 1:
            return 0x2F;
        case 2:
            return 0x30;
        case 3:
            return 0x31;
        case 4:
            return 0x32;
        }
        break;
    case CHARA_CASTER:
        switch (costume) {
        case 0:
            return 0x34;
        case 1:
            return 0x35;
        case 2:
            return 0x36;
        case 3:
            return 0x37;
        case 4:
            return 0x38;
        }
        break;
    case CHARA_GILGAMESH:
        switch (costume) {
        case 0:
            return 0x3A;
        case 2:
            return 0x3B;
        case 3:
            return 0x3D;
        case 4:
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

void StatusMenu_CallState(const void *state, StatusMenu *statusMenu)
{
    if (HAS_METHOD(state))
        CALL_METHOD(statusMenu, state);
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

void StatusMenu_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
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
    Stat *stat = (Stat *)&g_Save.masterId;
    int maxHp = stat->max;
    int hp = stat->cur;
    V numberPos;
    Layout *layout = &statusMenu->layout;
    Layout_GetPartPos(layout, Layout_FindPart(layout, s_st_hp_01), (Vec2 *)&numberPos);
    numberPos.y += 12.0f;
    LayoutColor numberColor = Layout_GetPartColorNamed(layout, g_StatusMenuPlayerPanelSharNo0004Part);
    {
        V slashPos;
        Layout_ReadPartPos(layout, s_shar_no_00_12, slashPos);
        (*(V *)&statusMenu->player.slash.pos) = slashPos;
        statusMenu->player.slash.color = numberColor.word;
    }
    V hpPos;
    Layout_ReadPartPos(layout, g_StatusMenuStHpGage01Part, hpPos);
    LayoutColor hpColor = Layout_GetPartColorNamed(layout, g_StatusMenuStHpGage01Part);
    Gauge_SetPos(&statusMenu->player.hpGauge, (const Pos2W *)&hpPos);
    Gauge_SetColor(&statusMenu->player.hpGauge, hpColor.word);
    Gauge_SetRate(&statusMenu->player.hpGauge, maxHp <= 0 ? 0.0f : (float)hp / (float)maxHp);
    V expPos;
    Layout_ReadPartPos(layout, g_StatusMenuShar32x3212Part, expPos);
    LayoutColor expColor = Layout_GetPartColorNamed(layout, g_StatusMenuShar32x3212Part);
    Gauge_SetPos(&statusMenu->player.mpGauge, (const Pos2W *)&expPos);
    int gaugeColor = 0xC8FFFFFF;
    if (expColor.rgba[3] < 0xC8)
        gaugeColor = (expColor.rgba[3] << 24) | 0xFFFFFF;
    Gauge_SetColor(&statusMenu->player.mpGauge, gaugeColor);
    int nextExp = Level_GetNextExp(g_Save.servantLevel);
    int restExp = nextExp - g_Save.nextExp;
    float rate = 0.0f;
    if (restExp > 0)
        rate = (float)restExp / (float)nextExp;
    Gauge_SetRate(&statusMenu->player.mpGauge, rate);
    int level = stat->lv;
    int tens = level / 10;
    if (tens < 0)
        tens = 0;
    else if (tens >= 10)
        tens = 9;
    {
        V tensPos;
        Layout_ReadPartPos(layout, g_StatusMenuSharNo0501Part, tensPos);
        LayoutColor tensColor = Layout_GetPartColorNamed(layout, g_StatusMenuSharNo0501Part);
        if (tens == 0 && tensColor.rgba[3] > 0x96)
            tensColor.rgba[3] = 0x96;
        (*(V *)&statusMenu->player.bars[0].pos) = tensPos;
        Alpha(&statusMenu->player.bars[0], tensColor.word);
        Surface_SetResource(&statusMenu->player.bars[0], g_StatusRoundDigitImages[tens]);
    }
    int ones = level % 10;
    {
        V onesPos;
        Layout_ReadPartPos(layout, g_StatusMenuSharNo0500Part, onesPos);
        LayoutColor onesColor = Layout_GetPartColorNamed(layout, g_StatusMenuSharNo0500Part);
        (*(V *)&statusMenu->player.bars[1].pos) = onesPos;
        Alpha(&statusMenu->player.bars[1], onesColor.word);
        Surface_SetResource(&statusMenu->player.bars[1], g_StatusRoundDigitImages[ones]);
    }
}

union TintColor {
    int word;
    COLOR_BYTES(rgba);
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

inline Pos2W Add(const Pos2W &pos, const Pos2W &b)
{
    return Vfpu_Vec2Add(&pos, &b);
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

inline void SetFade(Surface &surface, int k)
{
    int a = Alpha(k);
    surface.color =
        a << 24 | ((surface.color >> 16) & 0xFF) << 16 | ((surface.color >> 8) & 0xFF) << 8 | (surface.color & 0xFF);
}

static inline void DrawServantSkillText(StatusMenu *statusMenu, const Pos2W &iconPos, Pos2W &namePos, Pos2W &detailPos,
    const TintColor &color, int &shownSkill, const int &id)
{
    const char *name = ChaData_Text2(id);
    Layout_DrawText(
        &statusMenu->layout, (const Vec2 *)&namePos, (const Vec2 *)&g_LayoutTextScale, name, color.word, 16, 3);
    const char *detail = ChaData_Text3(id);
    Layout_DrawText(
        &statusMenu->layout, (const Vec2 *)&detailPos, (const Vec2 *)&g_LayoutTextScale, detail, color.word, 16, 3);
    if (name || detail) {
        int icon = Skill_GetIcon(id);
        Surface_SetResource(&statusMenu->extra.surface370, icon);
        statusMenu->extra.surface370.pos = iconPos;
        statusMenu->extra.surface370.flags &= ~g_SurfaceHidden;
    }
    shownSkill = id;
}

static inline void DrawCostumeNumber(
    StatusMenu *statusMenu, int baseColor, int number, Pos2W &size, Pos2W &pos, LayoutColor &color)
{
    Layout_GetPartPos(&statusMenu->layout,
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part2), (Vec2 *)&pos);
    size.x = 411.0f;
    size.y = 7.0f;
    pos += size;
    pos.x += g_SmallDigitWidth;
    pos.y -= 2.0f;
    color.word = baseColor;
    color.rgba[0] = 0xD8;
    color.rgba[1] = 0xF6;
    color.rgba[2] = 0x7E;
    size.x = 13.0f;
    size.y = D_089B85DC;
    int digitColor = color.word;
    Number_DrawEx(g_StatusProfileDigitImages2, (Vec2A *)&size, (Vec2A *)&pos, number, 1, 1, digitColor, 1, 15, 0, 0);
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
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont00Part), (Vec2 *)&p);
        p.x -= 8.0f;
        LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuFont00Part);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale,
            nm->a, c.word, 16, 3);
        p.x += BY_LANGUAGE(
            g_DefaultTextSize * (Text_MeasureExpanded((unsigned char *)nm->a, -1) + 1), English_GetWidth(nm->a));
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale,
            nm->b, c.word, 16, 3);
    }
    {
        const char *q = nm->c;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuFont04Part), (Vec2 *)&p);
        int n = Text_MeasureExpanded((unsigned char *)q, -1);
        p.x -= BY_LANGUAGE(n * g_LayoutTextScale.x, English_GetWidth(q));
        LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuFont04Part);
        Layout_DrawText((Layout *)((char *)&statusMenu->layout), (const Vec2 *)&p, (const Vec2 *)&g_LayoutTextScale, q,
            c.word, 16, 3);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon00Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuIcon00Part);
        statusMenu->player.equipIcons[0].pos = p;
        SetFade(statusMenu->player.equipIcons[0], c.word);
        statusMenu->player.equippedMarks[0].pos = p;
        SetFade(statusMenu->player.equippedMarks[0], c.word);
    }
    EquipParam *it = (EquipParam *)Equip_GetSlot0();
    if (it) {
        Layout_DrawTextNamed(&statusMenu->layout, g_StatusMenuFont01Part, &g_LayoutTextScale, it->name,
            (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
        statusMenu->player.equippedMarks[0].flags &= ~g_SurfaceHidden;
    } else {
        Layout_DrawTextNamed(&statusMenu->layout, g_StatusMenuFont01Part, &g_LayoutTextScale, g_EquipSlotEmptyText,
            (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
        statusMenu->player.equippedMarks[0].flags |= g_SurfaceHidden;
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuIcon01Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuIcon01Part);
        statusMenu->player.equipIcons[1].pos = p;
        SetFade(statusMenu->player.equipIcons[1], c.word);
        statusMenu->player.equippedMarks[1].pos = p;
        SetFade(statusMenu->player.equippedMarks[1], c.word);
    }
    {
        EquipParam *it = (EquipParam *)Equip_GetSlot1();
        if (it) {
            Layout_DrawTextNamed(&statusMenu->layout, g_StatusMenuFont02Part, &g_LayoutTextScale, it->name,
                (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
            statusMenu->player.equippedMarks[1].flags &= ~g_SurfaceHidden;
        } else {
            Layout_DrawTextNamed(&statusMenu->layout, g_StatusMenuFont02Part, &g_LayoutTextScale, g_EquipSlotEmptyText,
                (const Vec2 *)&Pos2W(-8.0f, 0.0f), 16, 3, -1, 0);
            statusMenu->player.equippedMarks[1].flags |= g_SurfaceHidden;
        }
    }
    {
        Pos2W z;
        Pos2W p1(0.0f, 0.0f);
        Layout_GetPartPos(
            &statusMenu->layout, Layout_FindPart((Layout *)((char *)&statusMenu->layout), D_08A291A8), (Vec2 *)&p1);
        LayoutColor c1 = Layout_GetPartColorNamed(&statusMenu->layout, D_08A291A8);
        int n1 = t->paramPoints;
        p1.x -= (Number_CountDigits(n1) - 1) * g_SmallDigitWidth;
        p1.x += 8.0f;
        p1.y -= 2.0f;
        Number_Draw(&p1, n1, 2, 0, c1.word, 1, 15);
        Pos2W p2(0.0f, 0.0f);
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0101Part), (Vec2 *)&p2);
        LayoutColor c2 = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuSharNo0101Part);
        int n2 = t->totalExp;
        p2.x -= (Number_CountDigits(n2) - 1) * g_SmallDigitWidth;
        p2.x += 8.0f;
        p2.y -= 2.0f;
        z = DigitSize();
        Number_DrawEx(g_StatusProfileDigitImages, (Vec2A *)&z, (Vec2A *)&p2, n2, 6, 0, c2.word, 1, 15, 0, 0);
        Pos2W p3(0.0f, 0.0f);
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0102Part), (Vec2 *)&p3);
        LayoutColor c3 = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuSharNo0102Part);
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
        Layout_GetPartPos(&statusMenu->layout,
            Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuSharNo0005Part), (Vec2 *)&p);
        p.x -= D_08A2E270.x * 2.0f;
        p.x -= 4.0f;
        p.y += 2.0f;
        LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuSharNo0005Part);
        z.x = 12.0f;
        z.y = 12.0f;
        Number_DrawEx(g_StatusDigitImages, (Vec2A *)&z, (Vec2A *)&p, n, 3, 0, c.word, 1, 15, 1, Shade(c));
        {
            Pos2W z;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&statusMenu->layout,
                Layout_FindPart(&statusMenu->layout, g_StatusMenuProfileSharNo0004Part), (Vec2 *)&p);
            p.x -= D_08A2E270.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuProfileSharNo0004Part);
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
    Layout_GetPartPos(&statusMenu->layout,
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileStBg01Part), (Vec2 *)&a);
    Pos2W p1(a.x + 17.0f + g_LayoutTextOffsetY - 4.0f, a.y + 3.0f + D_08A2E264 - 8.0f);
    Pos2W p2(a.x + 35.0f + g_LayoutTextOffsetY, a.y + 4.0f + D_08A2E264);
    Pos2W p3(a.x + 35.0f + g_LayoutTextOffsetY, a.y + 24.0f + D_08A2E264);
    int n = statusMenu->column + statusMenu->row * 2;
    if (n >= 10)
        n = 9;
    Pos2W b(0.0f, 0.0f);
    Layout_GetPartPos(&statusMenu->layout,
        Layout_FindPart((Layout *)((char *)&statusMenu->layout), g_StatusMenuProfileShar32x3200Part), (Vec2 *)&b);
    LayoutColor c = Layout_GetPartColorNamed(&statusMenu->layout, g_StatusMenuProfileShar32x3200Part);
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
            Surface_SetResource(&statusMenu->extra.surface370, res);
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
            DrawServantSkillText(statusMenu, p1, p2, p3, w, sel, id);
        }
    }
    {
        Pos2W o;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&statusMenu->layout,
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
        LayoutColor c;
        DrawCostumeNumber(statusMenu, col, v, z, p, c);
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

void StatusMenu_SetParam(void *stateArg, const void *paramsArg)
{
    S *state = (S *)stateArg;
    const T *newParams = (const T *)paramsArg;
    T *params = &state->params;
    if (Diff(newParams, params)) {
        signed char started = newParams->started;
        params->started = started;
    }
}

struct __attribute__((aligned(16))) PositionSurfacesView : Pos2W {
    PositionSurfacesView()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

inline void SetAlphaAndHide(Surface *surface, int source)
{
    int color = surface->color;
    surface->color = (((source >> 24) & 0xFF) << 24) | (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) |
                     (color & 0xFF);
    surface->flags |= g_SurfaceHidden;
}

inline void Alpha3(Surface *surf, int c)
{
    surf->flags |= g_SurfaceHidden;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((surf->color >> 16) & 0xFF) << 16) |
                  (((surf->color >> 8) & 0xFF) << 8) | (surf->color & 0xFF);
}

void StatusMenu_PositionSurfaces(StatusMenu *statusMenu)
{
    Layout *layout = &statusMenu->layout;
    PositionSurfacesView a;
    Layout_ReadPartPos(layout, g_StatusMenuPositionSurfacesShar32x3200Part, a);
    LayoutColor partColor = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesShar32x3200Part);
    for (int i = 0; i < 10; i++)
        SetAlphaAndHide(&statusMenu->extra.rows[i], partColor.word);
    Alpha3(&statusMenu->extra.icon, partColor.word);
    Alpha3(&statusMenu->extra.surface370, partColor.word);
    Pos2W pos;
    pos.x = a.x + 36.0f + g_LayoutTextOffsetY;
    pos.y = a.y + 129.0f;
    PositionSurfacesView q;
    Layout_ReadPartPos(layout, g_StatusMenuPositionSurfacesStBg01Part, q);
    bool last = statusMenu->row == 5;
    PositionSurfacesView r;
    Layout_ReadPartPos(layout, g_StatusMenuPositionSurfacesSharCsr00Part, r);
    if (!last) {
        Pos2W off;
        float x = statusMenu->column, y = statusMenu->row;
        off.x = x * 217.0f;
        off.y = y * 21.0f;
        (Pos2W &)r = Add(r, off);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 1);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 0);
    } else {
        r.y = pos.y;
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 0);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 1);
    }
    Layout_SetAllPartOffsets(&statusMenu->indicator, (const Vec2 *)&r);
    MenuIndicator_Update(&statusMenu->indicator);
    SetAllPartAlpha(&statusMenu->indicator, partColor);
}

inline void Tint2(StatusMenu *statusMenu, LayoutColor color)
{
    for (int i = 0; i < statusMenu->indicator.partCount; i++)
        Layout_SetPartAlpha(&statusMenu->indicator, i, color);
}

inline void Show(Surface *surf)
{
    surf->flags &= ~g_SurfaceHidden;
}

inline void Place(Surface *surf, Pos2W *position)
{
    surf->flags |= g_SurfaceHidden;
    surf->pos = *position;
    position->y += 21.0f;
}

void StatusMenu_DrawExtraProfile(StatusMenu *statusMenu)
{
    Pos2W base(0.0f, 0.0f);
    Layout *layout = &statusMenu->layout;
    Layout_ReadPartPos(layout, g_StatusMenuExtraProfileShar32x3200Part, base);
    LayoutColor partColor = Layout_GetPartColorNamed(layout, g_StatusMenuExtraProfileShar32x3200Part);
    LayoutColor white;
    white.word = -1;
    white.rgba[3] = partColor.rgba[3];
    LayoutColor selected;
    selected.rgba[0] = 13;
    selected.rgba[1] = 48;
    selected.rgba[2] = 72;
    selected.rgba[3] = partColor.rgba[3];
    Pos2W leftIcon(base.x + 37.0f, base.y + 2.0f);
    Pos2W leftText(base.x + 56.0f, base.y + 4.0f + g_LayoutTextOffsetY);
    Pos2W rightIcon(base.x + 254.0f, base.y + 2.0f);
    Pos2W rightText(base.x + 274.0f, base.y + 3.0f + g_LayoutTextOffsetY);
    for (int i = 0; i < 10; i++) {
        if ((i & 1) == 0)
            Place(&statusMenu->extra.rows[i], &leftIcon);
        else
            Place(&statusMenu->extra.rows[i], &rightIcon);
    }
    unsigned int selection = statusMenu->column + statusMenu->row * 2;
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
                Surface_SetResource(&statusMenu->extra.rows[i], Skill_GetIcon(id));
                int textColor = white.word;
                if (i == selection)
                    textColor = selected.word;
                Show(&statusMenu->extra.rows[i]);
                statusMenu->extra.rows[i].Draw();
                if ((row & 1) == 0) {
                    Layout_DrawText(
                        layout, (const Vec2 *)&leftText, (const Vec2 *)&g_LayoutTextScale, name, textColor, 16, 3);
                    leftText.y += 21.0f;
                } else {
                    Layout_DrawText(
                        layout, (const Vec2 *)&rightText, (const Vec2 *)&g_LayoutTextScale, name, textColor, 16, 3);
                    rightText.y += 21.0f;
                }
                row++;
            }
        }
    }
    if (skill >= 0) {
        Pos2W lastBase(0.0f, 0.0f);
        Layout_ReadPartPos(layout, g_StatusMenuExtraProfileShar32x3202Part, lastBase);
        Pos2W lastText(lastBase.x + 46.0f, lastBase.y + 15.0f);
        Pos2W lastIcon(lastBase.x + 25.0f, lastBase.y + 7.0f);
        const char *text = ChaData_Text1(skill);
        if (Text_HasRuby((char *)text) == 1)
            lastText.y += 4.0f;
        int isSelected = statusMenu->row == 5;
        int textColor = white.word;
        if (isSelected)
            textColor = selected.word;
        Layout_DrawFormattedText(
            layout, (const Vec2 *)&lastText, (const Vec2 *)&g_LayoutTextScale, text, 0x50, textColor, 16, 3);
        int icon = Skill_GetIcon(skill);
        Surface_SetResource(&statusMenu->extra.icon, icon);
        statusMenu->extra.icon.flags &= ~g_SurfaceHidden;
        statusMenu->extra.icon.pos = lastIcon;
    }
    LayoutColor cursorColor = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesSharCsr00Part);
    Tint2(statusMenu, cursorColor);
    MenuIndicator_Draw(&statusMenu->indicator);
}
