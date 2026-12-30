#include "game/main_menu.h"
#include "game/array_funcs.h"
#include "game/asset_selection.h"
#include "game/chara_assets_funcs.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/day_funcs.h"
#include "game/day_result_globals.h"
#include "game/equip_funcs.h"
#include "game/equip_menu_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/gauge.h"
#include "game/gauge_funcs.h"
#include "game/item_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/layout_set_funcs.h"
#include "game/libc_funcs.h"
#include "game/main_menu_equip_page_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_globals.h"
#include "game/main_menu_item_page_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_packs_globals.h"
#include "game/main_menu_save_page_funcs.h"
#include "game/main_menu_sg_page_funcs.h"
#include "game/main_menu_state_funcs.h"
#include "game/main_menu_status_page_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/number_funcs.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_menu_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_funcs.h"
#include "game/sg_list_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/status_menu_funcs.h"
#include "game/surface_funcs.h"
#include "game/system_dialog.h"
#include "game/system_dialog_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern int g_MainMenuMotionCount;
extern int g_MainMenuSubMotionCount;
extern const char *const g_MainMenuGaugeImages[3];
extern const PartId g_MainMenuParts[11];
extern const int g_Round1Triggers[2];
extern const int g_Round2Triggers[2];
extern const int g_Round3Triggers[2];
extern const int g_Round4Triggers[2];
extern const int g_Round5Triggers[2];
extern const int g_Round6Triggers[2];
extern const int g_Round7Triggers[2];
extern const char *g_MainMenuMainServantImgPart;
extern const char *g_MainMenuSharNo0001Part;
extern const char *g_MainMenuMainMasterImgPart;
extern const char *g_MainMenuSharNo0002Part;
extern const char *g_MainMenuSharNo0100Part;
extern const char *g_MainMenuMainMoneyPart;
extern const char *g_MainMenuFont00Part;
extern const char *g_MainMenuSharNo0000Part;
extern const char *g_MainMenuMainHpGatePart;
extern const char *g_MainMenuSharNo0001Part2;
extern const char *g_MainMenuMainMpGage00Part;
extern const char *g_MainMenuSharNo0002Part2;
extern const char *g_MainMenuMainMpGage01Part;
extern int g_MainMenuDigits[1];
extern int g_MainMenuSmallDigits[1];
extern const char *g_MainMenuTriggerParts[4];
extern char g_MainMenuDtorNode[];
extern int __record_needed_destruction(void *);
extern char g_MainMenuSgPakName[1];
extern char g_MainMenuSgTxbPath[1];
extern StateOf<MainMenuParams> *MainMenuState_Ctor(StateOf<MainMenuParams> *s);
extern const char *g_MainMenuDigitImages[10];
extern ScreenStateFunc MainMenu_NoState_method;
extern char s_interface_mainmenu_0000_dat[1], s_interface_mainmenu_0001_dat[1], s_interface_mainmenu_i_cur_dat[1],
    s_interface_mainmenu_i_back_dat[1], s_interface_mainmenu_0000_mob[1], s_interface_mainmenu_0001_mob[1],
    s_interface_mainmenu_i_cur_mob[1], s_interface_mainmenu_i_back_mob[1], s_interface_mainmenu_0000_txb[1],
    s_interface_mainmenu_0001_txb[1], s_interface_mainmenu_0002_txb[1], s_pack_mainmenu_sg_s_02d[1],
    s_interface_mainmenu_main_sg_s_02d_txb[1];
extern const ScreenStateFunc MainMenu_UpdateMain_method, MainMenu_UpdateStatus_method, MainMenu_UpdateSg_method,
    MainMenu_UpdateEquip_method, MainMenu_UpdateItem_method, MainMenu_UpdateSave_method;
extern const char s_shar_no_01_00[1], s_shar_no_00_00[1], s_shar_no_00_02[1], s_shar_no_00_01[1],
    s_interface_mainmenu_help_bin[1], s_main_hp[1], s_main_mp_00[1], s_main_mp_01[1], s_main_hp_gate[1],
    s_main_master_lv[1], s_main_no_00_00[1], s_main_no_00_01[1], s_main_money[1], s_shar_ppt[1], s_main_comp[1],
    s_main_trigger[1], s_main_sgno[1], s_main_sg1[1], s_main_sg2[1], s_main_sg3[1], s_main_cgr_01[1];
}

bool MainMenu_LoadAssets(void)
{
    MainMenu_Unload();
    if (LayoutRes_Load(s_interface_mainmenu_0000_dat, 0x41C, 1) &&
        LayoutRes_Load(s_interface_mainmenu_0001_dat, 0x41D, 1) &&
        LayoutRes_Load(s_interface_mainmenu_i_cur_dat, 0x40A, g_MainMenuMotionCount) &&
        LayoutRes_Load(s_interface_mainmenu_i_back_dat, 0x40B, g_MainMenuSubMotionCount) &&
        ResTable_Add(s_interface_mainmenu_0000_mob, 0x41C) && ResTable_Add(s_interface_mainmenu_0001_mob, 0x41D) &&
        ResTable_Add(s_interface_mainmenu_i_cur_mob, 0x40A) && ResTable_Add(s_interface_mainmenu_i_back_mob, 0x40B) &&
        TexBank_Load(s_interface_mainmenu_0000_txb, 0x12C, 0) &&
        TexBank_Load(s_interface_mainmenu_0001_txb, 0x134, 0) &&
        TexBank_Load(s_interface_mainmenu_0002_txb, 0x137, 0)) {
        MainMenu_SetupLayouts((MainMenu *)&g_MainMenu);
        if (MainMenuPacks_Create() && CharaAssets_Create() && SgPack_Create())
            return 1;
    }
    return 0;
}

void MainMenu_Unload(void)
{
    SgPack_Delete();
    CharaAssets_Delete();
    MainMenuPacks_Delete();
    MainMenu_Release((MainMenu *)&g_MainMenu);
    ResTable_Remove(0x40B);
    ResTable_Remove(0x40A);
    ResTable_Remove(0x41D);
    ResTable_Remove(0x41C);
    LayoutRes_Unload(0x40B);
    LayoutRes_Unload(0x40A);
    LayoutRes_Unload(0x41D);
    LayoutRes_Unload(0x41C);
    TexBank_Free(0x137);
    TexBank_Free(0x134);
    TexBank_Free(0x12C);
}

void *MainMenu_GetInstance(void)
{
    return ((char *)&g_MainMenu);
}

void MainMenu_ResetAndReleaseEquip(void)
{
    MainMenu *obj = &g_MainMenu;
    char *base = (char *)obj;
    char *task = ((char *)&obj->state);
    MainMenuParams request;
    obj->equipRequested = 0;
    MainMenu_SetState((ScreenState *)task, MainMenu_UpdateMain_method, 0);
    MainMenu_SetPhase((ScreenState *)task, 0);
    MainMenuSgPage_Leave(base + 0x4B1);
    MainMenuEquipPage_Leave(base + 0x4B0);
    MainMenuStatusPage_Leave(base + 0x4AC);
    MainMenuSavePage_Leave(base + 0x4A4);
    MainMenuItemPage_Leave(base + 0x4A0);
    request.f4 = obj->params.f4;
    request.page = -1;
    MainMenu_SetParam(task, (const MainMenuParams *)&request);
    obj->saveFinished = 0;
    MainMenu_CloseStub(base + 0x120);
    SgPack_Release();
    MainMenuPacks_Release();
    Equip_ReleasePack();
}

unsigned char MainMenu_IsSaveFinished(void)
{
    return g_MainMenu.saveFinished;
}

struct P {
    char p[0x10];
    int priority;
};

int MainMenu_DrawCallback(int z, void *p)
{
    MainMenu *mainMenu;
    if (!((P *)p))
        return -1;
    mainMenu = &g_MainMenu;
    if (mainMenu->equipRequested == 1) {
        LayoutSet_SetPriority((Layout *)mainMenu, ((P *)p)->priority);
        MainMenu_DrawWidgets((Layout *)mainMenu);
    }
    return 0;
}

void MainMenu_RequestEquip(MainMenu *menu)
{
    if (menu->equipRequested == 0) {
        MainMenuPacks_Request();
        SgPack_Request();
        Equip_RequestPack();
        menu->equipRequested = 1U;
    }
}

void MainMenu_DisableFieldUi(void)
{
    FieldUi_Disable(0);
}

void MainMenu_EnableFieldUi(void)
{
    FieldUi_Enable();
}

void MainMenu_Dtor(char *s, int flags)
{
    if (s) {
        MainMenuState_Dtor(s + 0x4B4, 2);
        Layout *base = (Layout *)(s + 0x120);
        if (base) {
            FileBuf_Dtor((int)(s + 0x480), 2);
            __vec_delete(s + 0x3C0, 3, 0x40, Gauge_Dtor, 0, 0);
            Surface_Dtor((Surface *)(s + 0x370), 2);
            Surface_Dtor((Surface *)(s + 0x320), 2);
            Surface_Dtor((Surface *)(s + 0x2D0), 2);
            __vec_delete(s + 0x1E0, 3, 0x50, Surface_Dtor, 0, 0);
            Layout_Delete((Layout *)(s + 0x180), 2);
            Layout_Delete(base, 2);
        }
        LayoutSet_Dtor((Layout *)s, 2);
        if (flags & 1)
            Mem_Free(s);
    }
}

inline void Init(Surface *surface, int id)
{
    Surface_SetResource(surface, id);
    surface->priority = 14;
    surface->enabled = 1;
}

void MainMenu_SetupLayouts(MainMenu *menu)
{
    Layout_Setup(&menu->mainLayout, 0x41C, 0x41C, 0x12C, 1, 1);
    Layout_SetVar(&menu->mainLayout, 0, (int)MainMenu_DrawCallback);
    Layout_SetPart(&menu->mainLayout, 0, 0x134000B);
    Layout_SetFlags(&menu->mainLayout, (unsigned int)g_LayoutUseKeyOffsets);
    Vec2A a, b;
    a.x = 86.0f;
    a.y = 5.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    Vec2A *pb = &b;
    for (int i = 0; i < 3; i++)
        Gauge_Setup(&menu->gauges[i], (const Vec2W *)&a, pb, (int)g_MainMenuGaugeImages[i], 1, 14, 1.0f);
    Layout_Setup(&menu->textLayout, 0x41D, 0x41D, 0x12C, 1, 1);
    Init(&menu->partnerImage, -1);
    Init(&menu->playerImage, -1);
    Init(&menu->sgImage, -1);
    menu->sgImage.flags |= g_SurfaceAdditive;
    for (int i = 0; i < 3; i++)
        Init(&menu->slashes[i], 0x1340020);
    PartId parts[11];
    memcpy(parts, g_MainMenuParts, sizeof(parts));
    for (unsigned int i = 0; i < 11; i++)
        Layout_SetPartNamed(&menu->mainLayout, parts[i].name, parts[i].id);
    const char *hide[4] = {s_shar_no_01_00, s_shar_no_00_00, s_shar_no_00_02, s_shar_no_00_01};
    for (unsigned int i = 0; i < 4; i++)
        Layout_ShowPartNamed(&menu->mainLayout, hide[i], false);
    Layout_SetFlags(&menu->mainLayout, (unsigned int)g_PartUseKeyOffsets);
    MainMenu_InitWidgets((Layout *)menu);
    FileBuf_Load(&menu->text, (int)s_interface_mainmenu_help_bin);
    const char *names[10] = {s_main_hp, s_main_mp_00, s_main_mp_01, s_main_hp_gate, s_main_master_lv, s_main_no_00_00,
        s_main_no_00_01, s_main_money, s_shar_no_01_00, s_shar_ppt};
    for (unsigned int i = 0; i < 10; i++) {
        const char *n = names[i];
        Layout_SetPartPriority(&menu->mainLayout, Layout_FindPart(&menu->mainLayout, n),
            Layout_GetPartPriorityNamed(&menu->mainLayout, n) + 1);
    }
}

struct Sub {
    char p[0x340];
    struct Gauge l[3];
};

void MainMenu_Release(MainMenu *menu)
{
    FileBuf_Release((FileBuffer *)&menu->text);
    LayoutSet_Release((Layout *)menu);
    for (int i = 2; i >= 0; i--)
        Gauge_Release((Gauge *)&menu->gauges[i]);
    Layout_Release((Layout *)&menu->textLayout);
    Layout_Release((Layout *)&menu->mainLayout);
}

void MainMenu_UpdateItem(MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 4;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuItemPage_Enter(menu->itemPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        ItemMenu_Open();
        MainMenu_PlayLeave((Layout *)menu);
        MainMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (ItemMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            ItemMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (ItemMenu_IsDone() == 1)
            MainMenu_SetPhase(&menu->state, 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu) == 1)
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuItemPage_Leave(menu->itemPage);
        break;
    }
    MainMenu_UpdateLayout(&menu->mainLayout);
}

void MainMenu_UpdateSave(MainMenu *menu)
{
    MainMenuParams p;
    if (!g_SystemDialog)
        MainMenu_SetPhase(&menu->state, 6);
    else if (!(*(int *)&g_SystemDialog->saveDialog))
        MainMenu_SetPhase(&menu->state, 6);
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 5;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuSavePage_Enter(menu->savePage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        SaveMenu_Open(0, -1, -1);
        MainMenu_PlayLeave((Layout *)menu);
        MainMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (SaveMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            SaveMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3: {
        int r = SaveMenu_IsDone();
        if (r == 1)
            MainMenu_SetPhase(&menu->state, 4);
        else if (menu->saveFinished == 1)
            MainMenu_SetPhase(&menu->state, 6);
    } break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu))
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuSavePage_Leave(menu->savePage);
        break;
    }
    Layout_Update(&menu->mainLayout);
}

void MainMenu_UpdateStatus(MainMenu *menu)
{
    struct MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p.f4 = menu->params.f4;
        p.page = 1;
        MainMenu_SetParam(((char *)&menu->state), (const MainMenuParams *)&p);
        MainMenuStatusPage_Enter(menu->statusPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        StatusMenu_Open();
        MainMenu_PlayLeave((Layout *)menu);
        MainMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (StatusMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            StatusMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (StatusMenu_IsDone())
            MainMenu_SetPhase(&menu->state, 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu))
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuStatusPage_Leave(menu->statusPage);
        break;
    }
    Layout_Update(&menu->mainLayout);
}

void MainMenu_UpdateEquip(MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 3;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuEquipPage_Enter(&menu->equipPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (EquipMenu_Open(-1, -1) == 1) {
            MainMenu_PlayLeave((Layout *)menu);
            MainMenu_SetPhase(&menu->state, 2);
        } else
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 2:
        if (EquipMenu_IsReady() && MainMenu_IsLeaveDone(menu)) {
            EquipMenu_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (EquipMenu_IsDone() == 1)
            MainMenu_SetPhase(&menu->state, 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu))
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuEquipPage_Leave(&menu->equipPage);
        break;
    }
    MainMenu_UpdateLayout(&menu->mainLayout);
}

void MainMenu_UpdateSg(MainMenu *menu)
{
    MainMenuParams p;
    switch (menu->state.phase) {
    case 0:
        p = menu->params;
        p.page = 2;
        MainMenu_SetParam(((char *)&menu->state), &p);
        MainMenuSgPage_Enter(&menu->sgPage);
        MainMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (Sg_Open(0, 9) == 1) {
            MainMenu_PlayLeave((Layout *)menu);
            MainMenu_SetPhase(&menu->state, 2);
        } else
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 2:
        if (Sg_IsReady() && MainMenu_IsLeaveDone(menu)) {
            Sg_Start();
            MainMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (Sg_IsDone() == 1)
            MainMenu_SetPhase(&menu->state, 4);
        break;
    case 4:
        MainMenu_PlayReturn(menu);
        MainMenu_SetPhase(&menu->state, 5);
        break;
    case 5:
        if (MainMenu_IsReturnDone(menu))
            MainMenu_SetPhase(&menu->state, 6);
        break;
    case 6:
        MainMenu_SetState(&menu->state, MainMenu_UpdateMain_method, 0);
        MainMenuSgPage_Leave(&menu->sgPage);
        break;
    }
    MainMenu_UpdateLayout(&menu->mainLayout);
}

void MainMenu_PlayLeave(Layout *set)
{
    Layout_PlayMotion((Layout *)(set + 3), 1, 1, 0);
    Layout_StartFadeOut((Layout *)(set + 4), 1.0f, 0.25f);
}

void MainMenu_PlayReturn(MainMenu *menu)
{
    int motion = 2;
    switch (menu->selection) {
    case 0:
        motion = 2;
        break;
    case 1:
        motion = 3;
        break;
    case 2:
        motion = 4;
        break;
    case 3:
        motion = 5;
        break;
    case 4:
        motion = 6;
        break;
    }
    Layout_PlayMotion(&menu->mainLayout, motion, 1, 0);
    Layout_ResetParts(&menu->mainLayout);
    Layout_ClearFade(&menu->textLayout);
    Layout_PlayMotion(&menu->textLayout, 1, 1, 0);
}

int MainMenu_IsLeaveDone(MainMenu *menu)
{
    int result = Layout_IsMotionStopAt((Layout *)&menu->mainLayout, 1);
    return result;
}

int MainMenu_IsReturnDone(MainMenu *menu)
{
    return Layout_IsMotionStop(&menu->mainLayout);
}

static inline void AddPair(void *context, const int *pair, unsigned int *total)
{
    unsigned int i = 0;
    do {
        int entry = pair[i];
        *total += MainMenu_CountItem(context, entry >> 16, entry & 0xFFFF);
        ++i;
    } while (i < 2);
}

int MainMenu_CountRoundTriggers(void *context)
{
    unsigned int total = 0;
    switch (Day_GetNearestRound()) {
    case 1:
        AddPair(context, g_Round1Triggers, &total);
        break;
    case 2:
        AddPair(context, g_Round2Triggers, &total);
        break;
    case 3:
        AddPair(context, g_Round3Triggers, &total);
        break;
    case 4:
        AddPair(context, g_Round4Triggers, &total);
        break;
    case 5:
        AddPair(context, g_Round5Triggers, &total);
        break;
    case 6:
        AddPair(context, g_Round6Triggers, &total);
        break;
    case 7:
        AddPair(context, g_Round7Triggers, &total);
        break;
    }
    return (int)total;
}

int MainMenu_CountItem(void *s, int kind, int id)
{
    int n = 0, count = Item_CountOwnedInCategory(2), i;
    for (i = 0; i < count; i++) {
        int owned = 0;
        ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(i, 2, &owned);
        if (item && owned > 0 && item->category == kind && item->id == id)
            n++;
    }
    return n;
}

void MainMenu_DrawTextAtPart(MainMenu *hud, int id, int fallback, const char *part)
{
    bool lit = true;
    Layout *layout = &hud->textLayout;
    int key = id;
    if (key < 0) {
        key = fallback;
        lit = false;
    }
    const char *text = (const char *)(Chunk_Find((int *)(((char *)&hud->text)), key));
    float width = Text_Measure((char *)(text), (int)g_DefaultTextSize, 0);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, Layout_FindPart(layout, part), (Vec2 *)&pos);
    pos.x = pos.x - width + (*(Size2 *)&g_LayoutTextScale).w;
    pos.y = pos.y - (*(Size2 *)&g_LayoutTextScale).h * 0.5f + (*(Size2 *)&g_LayoutTextScale).h;
    LayoutColor color = Layout_GetPartColorNamed(layout, part);
    color.rgba[0] = 0xF0;
    color.rgba[1] = 0xF0;
    color.rgba[2] = 0xF0;
    if (!lit) {
        color.rgba[3] = color.rgba[3] >> 1;
    }
    int depth = Layout_GetPartPriorityNamed(layout, g_MainMenuMainTrigger00Part) + 1;
    Layout_DrawText(
        layout, (const Vec2 *)&pos, (const Vec2 *)((Size2 *)&g_LayoutTextScale), text, color.word, 0, depth + 1);
}

struct S1 {
    char pad0[0x36C];
    int selection;
    char pad370[0x8];
    int f378;
};

void MainMenu_ResetSelection(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->selection = 0;
    p0->f378 = -1;
}

void MainMenu_CloseStub(void *arg0)
{
}

void MainMenu_UpdateLayout(Layout *layout)
{
    Layout_Update(layout);
}

struct __attribute__((aligned(16))) Pos {
    float x, y;
    int z, w;

    Pos() {}

    Pos(float a, float b)
    {
        x = a;
        y = b;
    }

    Pos(const Pos &o)
    {
        x = o.x;
        y = o.y;
    }
};

inline void Set(Pos *self, float a, float b)
{
    self->x = a;
    self->y = b;
}

inline void Copy(Pos *self, const Pos &o)
{
    self->x = o.x;
    self->y = o.y;
}

struct Surf0 {
    Pos pos;
    char p[0x10];
    int color;
    int layer, priority;
    char q[0x10];
    int width, height;
    virtual void v0();
    virtual void v1();

    void SetPos(const Pos &p) { pos = p; }

    void Put(const Pos &p, int c)
    {
        pos = p;
        color = c;
        v1();
    }
};

struct Surf : Surf0 {};

struct MainMenuView {
    char p[0x120];
    Layout l120, l180;
    Surf s1E0, s230, s280, s2D0, s320, s370;
    Gauge g3C0, g400, g440;
    char chunk[0xC];
    int selection;
    char q[0xC];
    unsigned char equipRequested;
};

struct Info;

struct Stat {
    char p[0x48];
    int maxHp, maxMp, hp, mp;
};

struct Para {
    char p[0x12];
    short maxMp, mp;
};

struct Chara {
    char p[0x14];
    int money;
    char q[0xC50];
    Para master;
    char r[0x1D4];
    Stat servant;
};

struct Info : AssetSelection {
    Info() {}

    ~Info() { SgEntry_Dtor((AssetSelection *)this, 2); }
};

inline int Shade(LayoutColor &c)
{
    return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000);
}

inline int Alpha(int k)
{
    return (k >> 24) & 0xFF;
}

inline void SetFade(Surf &s, int k)
{
    int a = Alpha(k);
    s.color = a << 24 | ((s.color >> 16) & 0xFF) << 16 | ((s.color >> 8) & 0xFF) << 8 | (s.color & 0xFF);
}

void MainMenu_Draw(MainMenuView *menu)
{
    if (menu->equipRequested == 1) {
        Info st;
        *(AssetSelection *)&st = SgList_GetCurrent();
        Layout *lay = &menu->l180;
        Layout_ShowPartNamed(lay, s_main_comp, false);
        Layout_ShowPartNamed(lay, s_main_trigger, false);
        Layout_ShowPartNamed(lay, s_main_sgno, false);
        int ok = st.unlocked, busy = st.cleared;
        Layout *l2 = &menu->l120;
        if (ok == 1 && !busy) {
            int d = Layout_GetPartPriorityNamed(lay, g_MainMenuMainTrigger00Part) + 1;
            Layout_SetPartPriorityNamed(lay, s_main_comp, d);
            Layout_SetPartPriorityNamed(lay, s_main_trigger, d);
            Layout_SetPartPriorityNamed(lay, s_main_sgno, d);
            Layout_ShowPartNamed(lay, s_main_trigger, true);
            Layout_ShowPartNamed(lay, s_main_sgno, true);
            int n = st.level;
            switch (n) {
            case 0:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C0035);
                break;
            case 1:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C002D);
                break;
            case 2:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C002E);
                break;
            case 3:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C002F);
                Layout_ShowPartNamed(lay, s_main_comp, true);
                break;
            }
            int a = st.group;
            int id = a + 1;
            switch (a) {
            case 7:
                id = 7;
                break;
            case 8:
                id = 8;
                break;
            case 6:
                switch (g_Save.servantId) {
                case CHARA_SABER:
                    id = 10;
                    break;
                case CHARA_ARCHER:
                    id = 11;
                    break;
                case CHARA_CASTER:
                    id = 12;
                    break;
                case CHARA_GILGAMESH:
                    id = 13;
                    break;
                }
                break;
            }
            id *= 10;
            int fb = 9;
            int t1 = n > 0 ? id : -1;
            int t2 = n >= 2 ? id + 1 : -1;
            int t3 = n >= 3 ? id + 2 : -1;
            MainMenu_DrawTextAtPart((MainMenu *)menu, t1, fb, s_main_sg1);
            MainMenu_DrawTextAtPart((MainMenu *)menu, t2, fb, s_main_sg2);
            MainMenu_DrawTextAtPart((MainMenu *)menu, t3, fb, s_main_sg3);
        }
        {
            int part = Layout_FindPart((Layout *)l2, s_main_cgr_01);
            LayoutColor pc = Layout_GetPartColor(l2, part);
            if (Flag_Get(0x43)) {
                pc.rgba[0] = 0x1E;
                pc.rgba[1] = 0x5A;
                pc.rgba[2] = 0x52;
                Layout_SetPartColor(l2, part, pc);
            }
        }
        Layout_Draw(l2);
        if (ok == 1 && !busy) {
            Layout_Draw(lay);
            if (SgPack_IsLoaded()) {
                Surface_SetResource((Surface *)&menu->s370, SgPack_GetImage());
                int w = menu->s370.width, h = menu->s370.height;
                Pos p;
                Layout_GetPartPos(lay, Layout_FindPart((Layout *)lay, g_MainMenuMainTrigger00Part), (Vec2 *)&p);
                p.x -= (float)(w >> 1);
                p.y -= (float)(h >> 1);
                menu->s370.pos = p;
                menu->s370.priority = Layout_GetPartPriorityNamed(lay, g_MainMenuMainTrigger00Part);
                LayoutColor c = Layout_GetPartColorNamed(lay, g_MainMenuMainTrigger00Part);
                SetFade(menu->s370, c.word);
                Surface_Draw((Surface *)&menu->s370);
            }
        }
        if (MainMenuPacks_IsLoaded()) {
            Pos p;
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuMainServantImgPart), (Vec2 *)&p);
            Surface_SetResource((Surface *)&menu->s2D0, MainMenuPacks_GetPartnerImage());
            menu->s2D0.pos = p;
            menu->s2D0.priority = Layout_GetPartPriorityNamed(l2, g_MainMenuMainServantImgPart);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0001Part);
            menu->s2D0.color = c.word;
            Surface_Draw((Surface *)&menu->s2D0);
            {
                Pos p;
                Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuMainMasterImgPart), (Vec2 *)&p);
                Surface_SetResource((Surface *)&menu->s320, MainMenuPacks_GetPlayerImage());
                menu->s320.pos = p;
                menu->s320.priority = Layout_GetPartPriorityNamed(l2, g_MainMenuMainMasterImgPart);
                LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0002Part);
                menu->s320.color = c.word;
                Surface_Draw((Surface *)&menu->s320);
            }
        }
        {
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0100Part);
            int val = g_Save.money;
            int n = Number_CountDigits(val);
            Pos size(19.0f, 19.0f);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuSharNo0100Part), (Vec2 *)&p);
            p.x -= (float)n * size.x - size.y;
            Number_DrawEx(g_MainMenuDigits, (Vec2A *)&size, (Vec2A *)&p, val, n - 1, 0, c.word, 1, 15, false, 0);
            Pos q((float)-n * 11.0f + 6.0f, 0.0f);
            Layout_SetPartOffsetNamed(l2, g_MainMenuMainMoneyPart, (const Vec2 *)&q);
        }
        {
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuFont00Part);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuFont00Part), (Vec2 *)&p);
            p.x -= 8.0f;
            Pos size(15.0f, 15.0f);
            int id = menu->selection;
            if (id == 1 && Flag_Get(0x43))
                id = 5;
            Layout_DrawText(
                l2, (const Vec2 *)&p, (const Vec2 *)&size, (const char *)Chunk_Find(menu->chunk, id), c.word, 0, 3);
        }
        Chara *ch = (Chara *)&g_Save.startFlags;
        Stat *stat = &ch->servant;
        Para *para = &ch->master;
        {
            int v1 = stat->maxHp, v2 = stat->hp;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuSharNo0000Part), (Vec2 *)&a);
            Pos b(a);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0000Part);
            t.x = a.x - 42.0f;
            t.y = a.y;
            menu->s1E0.pos = t;
            menu->s1E0.color = c.word;
            menu->s1E0.v1();
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&t, (Vec2A *)&a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&t, (Vec2A *)&b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, g_MainMenuMainHpGatePart, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuMainHpGatePart), (Vec2 *)&p);
            LayoutColor gc = Layout_GetPartColorNamed(l2, g_MainMenuMainHpGatePart);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            Gauge_SetRate((Gauge *)&menu->g3C0, r);
            Gauge_SetPos((Gauge *)&menu->g3C0, (const Pos2W *)&p);
            Gauge_SetColor((Gauge *)&menu->g3C0, gc.word);
            Gauge_Draw((Gauge *)&menu->g3C0);
        }
        {
            int v1 = stat->maxMp, v2 = stat->mp;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuSharNo0001Part2), (Vec2 *)&a);
            Pos b(a);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0001Part2);
            t.x = a.x - 42.0f;
            t.y = a.y;
            menu->s230.pos = t;
            menu->s230.color = c.word;
            menu->s230.v1();
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&t, (Vec2A *)&a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&t, (Vec2A *)&b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, g_MainMenuMainMpGage00Part, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuMainMpGage00Part), (Vec2 *)&p);
            LayoutColor gc = Layout_GetPartColorNamed(l2, g_MainMenuMainMpGage00Part);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            Gauge_SetRate((Gauge *)&menu->g400, r);
            Gauge_SetPos((Gauge *)&menu->g400, (const Pos2W *)&p);
            Gauge_SetColor((Gauge *)&menu->g400, gc.word);
            Gauge_Draw((Gauge *)&menu->g400);
        }
        {
            int v1 = para->maxMp, v2 = para->mp;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuSharNo0002Part2), (Vec2 *)&a);
            Pos b(a);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0002Part2);
            t.x = b.x - 42.0f;
            t.y = b.y;
            menu->s280.pos = t;
            menu->s280.color = c.word;
            menu->s280.v1();
            Number_CountDigits(v1);
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&t, (Vec2A *)&a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            Number_CountDigits(v2);
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&t, (Vec2A *)&b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, g_MainMenuMainMpGage01Part, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart((Layout *)l2, g_MainMenuMainMpGage01Part), (Vec2 *)&p);
            LayoutColor gc = Layout_GetPartColorNamed(l2, g_MainMenuMainMpGage01Part);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            Gauge_SetRate((Gauge *)&menu->g440, r);
            Gauge_SetPos((Gauge *)&menu->g440, (const Pos2W *)&p);
            Gauge_SetColor((Gauge *)&menu->g440, gc.word);
            Gauge_Draw((Gauge *)&menu->g440);
        }
    }
    MainMenu_PollPacks();
}

struct Pair {
    int a;
    float b;
};

inline bool Is(const MainMenu *mainMenu, int k)
{
    return mainMenu->selection == k;
}

void MainMenu_UpdateMain(void *menu)
{
    switch (((MainMenu *)menu)->state.phase) {
    case 0:
        int one = 1;
        if (((MainMenu *)menu)->equipRequested == one) {
            MainMenu_DisableFieldUi();
            Pair t = (*(Pair *)&((MainMenu *)menu)->params);
            if (t.a == -1) {
                MainMenu_ResetSelection(((char *)&((MainMenu *)menu)->mainLayout));
                Layout_ResetParts((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)));
                Layout_PlayMotion((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)), 0, 1, 0);
                for (unsigned int i = 0; i < 4; i++)
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[i], true);
                Layout_PlayMotion((Layout *)(((char *)&((MainMenu *)menu)->textLayout)), 0, 1, 0);
                Layout_ClearFade((Layout *)(((char *)&((MainMenu *)menu)->textLayout)));
                switch (MainMenu_CountRoundTriggers((MainMenu *)menu)) {
                case 0:
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[1], true);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[3], true);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[0], false);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[2], false);
                    break;
                case 1:
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[0], true);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[3], true);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[1], false);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[2], false);
                    break;
                case 2:
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[0], true);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[2], true);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[1], false);
                    Layout_ShowPartNamed(
                        (Layout *)(((char *)&((MainMenu *)menu)->textLayout)), g_MainMenuTriggerParts[3], false);
                    break;
                }
                t.a = 0;
                MainMenu_SetParam(&(*(ScreenState *)&((MainMenu *)menu)->state), (const MainMenuParams *)&t);
                MainMenu_SetPhase((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), 1);
                Se_Play(0);
            } else if (((MainMenu *)menu)->saveFinished == one)
                MainMenu_ResetAndReleaseEquip();
            else {
                t.a = 0;
                MainMenu_SetParam(&(*(ScreenState *)&((MainMenu *)menu)->state), (const MainMenuParams *)&t);
                MainMenu_SetPhase((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), 3);
            }
        }
        break;
    case 1:
        if (Layout_IsMotionStop((Layout *)(((char *)&((MainMenu *)menu)->mainLayout))) == 1) {
            ((MainMenu *)menu)->f4D1 = 1;
            Layout_PlayMotion((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)), 2, 1, 0);
            MainMenu_SetPhase((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), 2);
        }
        break;
    case 2:
        if (Layout_IsMotionStop((Layout *)(((char *)&((MainMenu *)menu)->mainLayout))) == 1)
            MainMenu_SetPhase((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), 3);
        break;
    case 3:
        bool ok = MenuInput_IsCirclePressed(-1);
        if (ok) {
            int unit = 1;
            if (((MainMenu *)menu)->selection == unit && Flag_Get(0x43))
                ok = false;
            if (ok)
                Se_Play(SE_CONFIRM);
            else
                Se_Play(SE_REFUSED);
        }
        if (ok) {
            switch (((MainMenu *)menu)->selection) {
            case 0:
                MainMenu_SetState((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)),
                    MainMenu_UpdateStatus_method, false);
                break;
            case 1:
                MainMenu_SetState(
                    (ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), MainMenu_UpdateSg_method, false);
                break;
            case 2:
                MainMenu_SetState(
                    (ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), MainMenu_UpdateEquip_method, false);
                break;
            case 3:
                MainMenu_SetState(
                    (ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), MainMenu_UpdateItem_method, false);
                break;
            case 4:
                MainMenu_SetState(
                    (ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), MainMenu_UpdateSave_method, false);
                break;
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            ((MainMenu *)menu)->f4D1 = 0;
            Layout_StartFadeOut((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)), 1.0f, 0.25f);
            Layout_StartFadeOut((Layout *)(((char *)&((MainMenu *)menu)->textLayout)), 1.0f, 0.25f);
            MainMenu_SetPhase((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), 4);
            Se_Play(SE_CANCEL);
        } else {
            int sel = ((MainMenu *)menu)->selection;
            int r = MenuInput_SelectUpDownWrap((Selection *)&sel, 4, 0);
            if (sel != ((MainMenu *)menu)->selection) {
                unsigned int limit = 1;
                int dir = -1, m = -1;
                if (r == limit)
                    dir = 0;
                else if (r == 2)
                    dir = 1;
                int now = sel;
                switch (now) {
                case 0:
                    m = 2;
                    break;
                case 1:
                    m = 3;
                    break;
                case 2:
                    m = 4;
                    break;
                case 3:
                    m = 5;
                    break;
                case 4:
                    m = 6;
                    break;
                }
                ((MainMenu *)menu)->selection = now;
                Layout_PlayMotion((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)), m, 1, 0);
                ((MainMenu *)menu)->moveDir = dir;
            }
        }
        break;
    case 4:
        if (Layout_IsFadedOut((Layout *)(((char *)&((MainMenu *)menu)->mainLayout))) == 1) {
            ((MainMenu *)menu)->equipRequested = false;
            MainMenu_SetPhase((ScreenState *)(&(*(ScreenState *)&((MainMenu *)menu)->state)), 0);
            Layout_ClearFade((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)));
            Layout_ClearFade((Layout *)(((char *)&((MainMenu *)menu)->textLayout)));
            Pair t = (*(Pair *)&((MainMenu *)menu)->params);
            t.a = -1;
            MainMenu_SetParam(&(*(ScreenState *)&((MainMenu *)menu)->state), (const MainMenuParams *)&t);
            MainMenu_CloseStub(((char *)&((MainMenu *)menu)->mainLayout));
            MainMenu_EnableFieldUi();
            GameState_Set(0);
            SgPack_Release();
            MainMenuPacks_Release();
            Equip_ReleasePack();
        }
        break;
    }
    MainMenu_UpdateLayout((Layout *)(((char *)&((MainMenu *)menu)->mainLayout)));
}

void MainMenu_InitGlobal(void)
{
    MainMenu_Ctor((MainMenu *)(&g_MainMenu));
    __record_needed_destruction((&g_MainMenuDtorNode));
}

void MainMenu_InitWidgets(Layout *widgets)
{
    int index = 0;
    Layout *widget = &widgets[index];
    do {
        Layout_Setup(widget, 0x40B, 0x40B, 0x137, 0, 0);
        Layout_PlayMotion(widget, 0, 1, 0);
        Layout_SetPriority(widget, 8);
        Vec2A position;
        position.x = (float)(rand() & -2048) * 2.2305175662041e-07f;
        position.y = (float)(rand() & -2048) * 1.1129304766655e-07f;
        widget->pos = position;
        ++index;
        ++widget;
    } while (index < 3);
}

void MainMenu_UpdateWidgets(Layout *widgets)
{
    Vec2A position;
    int index = 0;
    Layout *widget = &widgets[index];
    do {
        Layout_Update(widget);
        if (Layout_IsMotionStop(widget) == 1) {
            float x = (float)(rand() & -2048) * 2.1420419216156006e-07f + 10.0f;
            float y = (float)(rand() & -2048) * 1.1129304766655e-07f;
            Vec2A *point = &position;
            position.x = x;
            position.y = y;
            bool loop = false;
            widget->pos = position;
            if (!(point->y < 120.0f))
                loop = true;
            Layout_PlayMotion(widget, 0, 1, loop);
        }
        ++index;
        ++widget;
    } while (index < 3);
}

void MainMenu_DrawWidgets(Layout *widgets)
{
    int i;
    for (i = 0; i < 3; i++)
        Layout_Draw(&widgets[i]);
}

void MainMenu_PollPacks(void)
{
    if (g_MainMenuPacks)
        MainMenuPacks_Poll((int)g_MainMenuPacks);
}

char *MainMenu_MakeSgPakName(AssetSelection *assetSelection)
{
    AssetSelection *selection = (AssetSelection *)assetSelection;
    int v = (int)SgEntry_GetCharaCode(selection->group);
    if (v) {
        int b = selection->level;
        if (b >= 0 && b < 4) {
            memset(g_MainMenuSgPakName, 0, 0x80);
            sprintf(g_MainMenuSgPakName, s_pack_mainmenu_sg_s_02d, v, b);
            return g_MainMenuSgPakName;
        }
    }
    return 0;
}

char *MainMenu_MakeSgTxbPath(AssetSelection *assetSelection)
{
    AssetSelection *selection = (AssetSelection *)assetSelection;
    int v = (int)SgEntry_GetCharaCode(selection->group);
    if (v) {
        int b = selection->level;
        if (b >= 0 && b < 4) {
            memset(g_MainMenuSgTxbPath, 0, 0x80);
            sprintf(g_MainMenuSgTxbPath, s_interface_mainmenu_main_sg_s_02d_txb, v, b);
            return g_MainMenuSgTxbPath;
        }
    }
    return 0;
}

extern "C" {
StateOf<MainMenuParams> *MainMenuState_Ctor(StateOf<MainMenuParams> *s)
{
    s->state.current = MainMenu_NoState_method;
    s->state.previous = MainMenu_NoState_method;
    s->state.phase = 0;
    s->params.page = -1;
    s->params.f4 = 0.0f;
    return s;
}
}

void MainMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (MainMenu::*Fn)();

void MainMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((MainMenu *)o)->**((const Fn *)f))();
}

void MainMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void MainMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    MainMenu_SetStateRef(state, &copy, force);
}

void MainMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void MainMenu_SetParam(void *state, const MainMenuParams *mainMenuParams)
{
    if (*mainMenuParams != ((StateOf<MainMenuParams> *)state)->params) {
        MainMenuParams *params = &((StateOf<MainMenuParams> *)state)->params;
        *params = *mainMenuParams;
    }
}

struct CtorView {
    int a, b;
};

extern "C" {
extern struct CtorView MainMenu_UpdateMain_method2;
}

MainMenu *MainMenu_Ctor(MainMenu *menu)
{
    struct CtorView t, u;
    LayoutSet_Ctor((Layout *)menu);
    Layout_Init(&menu->mainLayout);
    Layout_Init(&menu->textLayout);
    __vec_new(((char *)&menu->slashes), 3, 0x50, Surface_Ctor);
    Surface_Ctor(&menu->partnerImage);
    Surface_Ctor(&menu->playerImage);
    Surface_Ctor(&menu->sgImage);
    __vec_new(((char *)&menu->gauges), 3, 0x40, Gauge_Ctor);
    FileBuf_Ctor(&menu->text);
    menu->selection = 0;
    menu->f490 = 0;
    menu->moveDir = -1;
    menu->f498 = -1;
    menu->equipRequested = 0;
    MainMenuItemPage_Ctor(menu->itemPage);
    MainMenuSavePage_Ctor(menu->savePage);
    MainMenuStatusPage_Ctor(menu->statusPage);
    MainMenuEquipPage_Ctor(&menu->equipPage);
    MainMenuSgPage_Ctor(&menu->sgPage);
    MainMenuState_Ctor((StateOf<MainMenuParams> *)&menu->state);
    menu->saveFinished = 0;
    menu->f4D1 = 0;
    u = MainMenu_UpdateMain_method2;
    t = u;
    MainMenu_SetStateRef((ScreenState *)&menu->state, (const ScreenStateFunc *)&t, 0);
    return menu;
}

void MainMenu_UpdateDigits(unsigned char *screen)
{
    MainMenu_CallState(screen + 0x4B4, screen);
    Layout_Update((Layout *)(screen + 0x180));
    MainMenu_UpdateWidgets((Layout *)screen);
    if (screen[0x49C] == 1) {
        short *stats = ((short *)&g_Save.masterId);
        int value = stats[1];
        Layout *layout = (Layout *)(screen + 0x120);
        int part = Layout_FindPart(layout, s_main_no_00_01);
        int tens = value / 10;
        if (tens < 0)
            tens = 0;
        else if (tens >= 10)
            tens = 9;
        Layout_SetPart(layout, part, (int)g_MainMenuDigitImages[tens]);
        if (!tens) {
            LayoutColor dim;
            dim.rgba[3] = 150;
            Layout_MulPartAlpha(layout, part, dim);
        } else {
            LayoutColor opaque;
            opaque.rgba[3] = 255;
            Layout_MulPartAlpha(layout, part, opaque);
        }
        Layout_SetPartNamed(layout, s_main_no_00_00, (int)(g_MainMenuDigitImages[value % 10]));
    }
    MainMenuPacks_Update();
    SgPack_Update();
}
