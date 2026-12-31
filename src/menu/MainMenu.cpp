#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/force_inline.h"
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
#ifdef CCC_PORT
#include "menu_pointer.h"
#include "wide.h"
#endif

extern "C" {
extern int g_MainMenuMotionCount;
extern int g_MainMenuSubMotionCount;
extern REF(const char) const g_MainMenuGaugeImages[3];
extern const PartId g_MainMenuParts[11];
extern const int g_Round1Triggers[2];
extern const int g_Round2Triggers[2];
extern const int g_Round3Triggers[2];
extern const int g_Round4Triggers[2];
extern const int g_Round5Triggers[2];
extern const int g_Round6Triggers[2];
extern const int g_Round7Triggers[2];
extern REF(const char) g_MainMenuMainServantImgPart;
extern REF(const char) g_MainMenuSharNo0001Part;
extern REF(const char) g_MainMenuMainMasterImgPart;
extern REF(const char) g_MainMenuSharNo0002Part;
extern REF(const char) g_MainMenuSharNo0100Part;
extern REF(const char) g_MainMenuMainMoneyPart;
extern REF(const char) g_MainMenuFont00Part;
extern REF(const char) g_MainMenuSharNo0000Part;
extern REF(const char) g_MainMenuMainHpGatePart;
extern REF(const char) g_MainMenuSharNo0001Part2;
extern REF(const char) g_MainMenuMainMpGage00Part;
extern REF(const char) g_MainMenuSharNo0002Part2;
extern REF(const char) g_MainMenuMainMpGage01Part;
extern int g_MainMenuDigits[UNSIZED];
extern int g_MainMenuSmallDigits[UNSIZED];
extern REF(const char) g_MainMenuTriggerParts[4];
extern char g_MainMenuDtorNode[];
extern int __record_needed_destruction(void *);
extern char g_MainMenuSgPakName[UNSIZED];
extern char g_MainMenuSgTxbPath[UNSIZED];
extern StateOf<MainMenuParams> *MainMenuState_Ctor(StateOf<MainMenuParams> *s);
extern REF(const char) g_MainMenuDigitImages[10];
extern ScreenStateFunc MainMenu_NoState_method;
extern char s_interface_mainmenu_0000_dat[UNSIZED], s_interface_mainmenu_0001_dat[UNSIZED],
    s_interface_mainmenu_i_cur_dat[UNSIZED], s_interface_mainmenu_i_back_dat[UNSIZED],
    s_interface_mainmenu_0000_mob[UNSIZED], s_interface_mainmenu_0001_mob[UNSIZED],
    s_interface_mainmenu_i_cur_mob[UNSIZED], s_interface_mainmenu_i_back_mob[UNSIZED],
    s_interface_mainmenu_0000_txb[UNSIZED], s_interface_mainmenu_0001_txb[UNSIZED],
    s_interface_mainmenu_0002_txb[UNSIZED], s_pack_mainmenu_sg_s_02d[UNSIZED],
    s_interface_mainmenu_main_sg_s_02d_txb[UNSIZED];
extern const ScreenStateFunc MainMenu_UpdateMain_method, MainMenu_UpdateStatus_method, MainMenu_UpdateSg_method,
    MainMenu_UpdateEquip_method, MainMenu_UpdateItem_method, MainMenu_UpdateSave_method;
extern const char s_shar_no_01_00[UNSIZED], s_shar_no_00_00[UNSIZED], s_shar_no_00_02[UNSIZED],
    s_shar_no_00_01[UNSIZED], s_interface_mainmenu_help_bin[UNSIZED], s_main_hp[UNSIZED], s_main_mp_00[UNSIZED],
    s_main_mp_01[UNSIZED], s_main_hp_gate[UNSIZED], s_main_master_lv[UNSIZED], s_main_no_00_00[UNSIZED],
    s_main_no_00_01[UNSIZED], s_main_money[UNSIZED], s_shar_ppt[UNSIZED], s_main_comp[UNSIZED], s_main_trigger[UNSIZED],
    s_main_sgno[UNSIZED], s_main_sg1[UNSIZED], s_main_sg2[UNSIZED], s_main_sg3[UNSIZED], s_main_cgr_01[UNSIZED];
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
        MainMenu_SetupLayouts(&g_MainMenu);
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
    MainMenu_Release(&g_MainMenu);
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
    return &g_MainMenu;
}

void MainMenu_ResetAndReleaseEquip(void)
{
    MainMenu *menu = &g_MainMenu;
    ScreenState *state = &menu->state;
    MainMenuParams next;
    menu->equipRequested = 0;
    MainMenu_SetState(state, MainMenu_UpdateMain_method, 0);
    MainMenu_SetPhase(state, 0);
    MainMenuSgPage_Leave(&menu->sgPage);
    MainMenuEquipPage_Leave(&menu->equipPage);
    MainMenuStatusPage_Leave(menu->statusPage);
    MainMenuSavePage_Leave(menu->savePage);
    MainMenuItemPage_Leave(menu->itemPage);
    next.f4 = menu->params.f4;
    next.page = -1;
    MainMenu_SetParam(state, &next);
    menu->saveFinished = 0;
    MainMenu_CloseStub(&menu->mainLayout);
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

int MainMenu_DrawCallback(int unused, void *task)
{
    MainMenu *mainMenu;
    if (!task)
        return -1;
    mainMenu = &g_MainMenu;
    if (mainMenu->equipRequested == 1) {
        LayoutSet_SetPriority((Layout *)mainMenu, ((P *)task)->priority);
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

void MainMenu_Dtor(MainMenu *menu, int flags)
{
    if (menu) {
        MainMenuState_Dtor(&menu->state, 2);
        Layout *base = &menu->mainLayout;
        if (base) {
            FileBuf_Dtor((Addr)&menu->text, 2);
            __vec_delete(&menu->gauges, 3, 0x40, Gauge_Dtor, 0, 0);
            Surface_Dtor(&menu->sgImage, 2);
            Surface_Dtor(&menu->playerImage, 2);
            Surface_Dtor(&menu->partnerImage, 2);
            __vec_delete(&menu->slashes, 3, 0x50, Surface_Dtor, 0, 0);
            Layout_Delete(&menu->textLayout, 2);
            Layout_Delete(base, 2);
        }
        LayoutSet_Dtor((Layout *)menu, 2);
        if (flags & 1)
            Mem_Free(menu);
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
    Layout_SetVar(&menu->mainLayout, 0, (Addr)MainMenu_DrawCallback);
    Layout_SetPart(&menu->mainLayout, 0, 0x134000B);
    Layout_SetFlags(&menu->mainLayout, (unsigned int)g_LayoutUseKeyOffsets);
    Vec2A gaugeStart, gaugeEnd;
    gaugeStart.x = 86.0f;
    gaugeStart.y = 5.0f;
    gaugeEnd.x = 0.0f;
    gaugeEnd.y = 0.0f;
    Vec2A *gaugeEndPtr = &gaugeEnd;
    for (int i = 0; i < 3; i++)
        Gauge_Setup(
            &menu->gauges[i], (const Vec2W *)&gaugeStart, gaugeEndPtr, (Addr)g_MainMenuGaugeImages[i], 1, 14, 1.0f);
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
    REF(const char) hide[4] = {s_shar_no_01_00, s_shar_no_00_00, s_shar_no_00_02, s_shar_no_00_01};
    for (unsigned int i = 0; i < 4; i++)
        Layout_ShowPartNamed(&menu->mainLayout, hide[i], false);
    Layout_SetFlags(&menu->mainLayout, (unsigned int)g_PartUseKeyOffsets);
    MainMenu_InitWidgets((Layout *)menu);
    FileBuf_Load(&menu->text, (Addr)s_interface_mainmenu_help_bin);
    REF(const char)
    names[10] = {s_main_hp, s_main_mp_00, s_main_mp_01, s_main_hp_gate, s_main_master_lv, s_main_no_00_00,
        s_main_no_00_01, s_main_money, s_shar_no_01_00, s_shar_ppt};
    for (unsigned int i = 0; i < 10; i++) {
        const char *name = names[i];
        Layout_SetPartPriority(&menu->mainLayout, Layout_FindPart(&menu->mainLayout, name),
            Layout_GetPartPriorityNamed(&menu->mainLayout, name) + 1);
    }
}

void MainMenu_Release(MainMenu *menu)
{
    FileBuf_Release((FileBuffer *)&menu->text);
    LayoutSet_Release((Layout *)menu);
    for (int i = 2; i >= 0; i--)
        Gauge_Release(&menu->gauges[i]);
    Layout_Release(&menu->textLayout);
    Layout_Release(&menu->mainLayout);
}

void MainMenu_UpdateItem(MainMenu *menu)
{
    MainMenuParams params;
    switch (menu->state.phase) {
    case 0:
        params = menu->params;
        params.page = 4;
        MainMenu_SetParam(&menu->state, &params);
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
    MainMenuParams params;
    if (!g_SystemDialog)
        MainMenu_SetPhase(&menu->state, 6);
    else if (!g_SystemDialog->saveDialog)
        MainMenu_SetPhase(&menu->state, 6);
    switch (menu->state.phase) {
    case 0:
        params = menu->params;
        params.page = 5;
        MainMenu_SetParam(&menu->state, &params);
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
        int isDone = SaveMenu_IsDone();
        if (isDone == 1)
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
    struct MainMenuParams params;
    switch (menu->state.phase) {
    case 0:
        params.f4 = menu->params.f4;
        params.page = 1;
        MainMenu_SetParam(&menu->state, &params);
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
    MainMenuParams params;
    switch (menu->state.phase) {
    case 0:
        params = menu->params;
        params.page = 3;
        MainMenu_SetParam(&menu->state, &params);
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
    MainMenuParams params;
    switch (menu->state.phase) {
    case 0:
        params = menu->params;
        params.page = 2;
        MainMenu_SetParam(&menu->state, &params);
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

void MainMenu_PlayLeave(Layout *layouts)
{
    Layout_PlayMotion((layouts + 3), 1, 1, 0);
    Layout_StartFadeOut((layouts + 4), 1.0f, 0.25f);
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
    int result = Layout_IsMotionStopAt(&menu->mainLayout, 1);
    return result;
}

int MainMenu_IsReturnDone(MainMenu *menu)
{
    return Layout_IsMotionStop(&menu->mainLayout);
}

static inline void AddPair(void *menu, const int *triggers, unsigned int *total)
{
    unsigned int i = 0;
    do {
        int entry = triggers[i];
        *total += MainMenu_CountItem(menu, entry >> 16, entry & 0xFFFF);
        ++i;
    } while (i < 2);
}

int MainMenu_CountRoundTriggers(void *menu)
{
    unsigned int total = 0;
    switch (Day_GetNearestRound()) {
    case 1:
        AddPair(menu, g_Round1Triggers, &total);
        break;
    case 2:
        AddPair(menu, g_Round2Triggers, &total);
        break;
    case 3:
        AddPair(menu, g_Round3Triggers, &total);
        break;
    case 4:
        AddPair(menu, g_Round4Triggers, &total);
        break;
    case 5:
        AddPair(menu, g_Round5Triggers, &total);
        break;
    case 6:
        AddPair(menu, g_Round6Triggers, &total);
        break;
    case 7:
        AddPair(menu, g_Round7Triggers, &total);
        break;
    }
    return (int)total;
}

int MainMenu_CountItem(void *menu, int kind, int id)
{
    int found = 0, count = Item_CountOwnedInCategory(2), i;
    for (i = 0; i < count; i++) {
        int owned = 0;
        ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(i, 2, &owned);
        if (item && owned > 0 && item->category == kind && item->id == id)
            found++;
    }
    return found;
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
    const char *text = (const char *)(Chunk_Find(&hud->text, key));
    float width = Text_Measure(text, (int)g_DefaultTextSize, 0);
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

struct MainMenuPage {
    char pad0[0x36C];
    int selection;
    char pad370[0x8];
    int moveDir;
};

void MainMenu_ResetSelection(void *p0Arg)
{
    MainMenuPage *page = (MainMenuPage *)p0Arg;
    page->selection = 0;
    page->moveDir = -1;
}

void MainMenu_CloseStub(void *unused)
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

    ~Info() { SgEntry_Dtor(this, 2); }
};

inline int Shade(LayoutColor &color)
{
    return color.rgba[1] << 8 | color.rgba[0] | color.rgba[2] << 16 |
           (color.rgba[3] < 0x96 ? color.rgba[3] << 24 : 0x96000000);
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

static inline void DrawSlash(MainMenu *menu, int i, Pos &pos, LayoutColor &color)
{
    *(Pos *)&menu->slashes[i].pos = pos;
    menu->slashes[i].color = color.word;
    menu->slashes[i].Draw();
}

static inline void DrawGauge(Gauge *gauge, float rate, Pos &pos, LayoutColor &color)
{
    Gauge_SetRate(gauge, rate);
    Gauge_SetPos(gauge, (const Pos2W *)&pos);
    Gauge_SetColor(gauge, color.word);
    Gauge_Draw(gauge);
}

static inline int FirstTextOfGroup(int group)
{
    int id = group + 1;
    switch (group) {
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
    return id;
}

#define DRAW_SERVANT_GAUGE(index, maxField, field, numberPart, gaugePart)                                              \
    {                                                                                                                  \
        int maxValue = servant->maxField, value = servant->field;                                                      \
        Pos size2;                                                                                                     \
        Pos group(0.0f, 0.0f);                                                                                         \
        Layout_ReadPartPos(mainLayout, numberPart, group);                                                             \
        Pos valuePos(group);                                                                                           \
        LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, numberPart);                                       \
        size2.x = group.x - 42.0f;                                                                                     \
        size2.y = group.y;                                                                                             \
        DrawSlash(menu, index, size2, partTint);                                                                       \
        group.x += -28.0f;                                                                                             \
        group.y += 2.0f;                                                                                               \
        size2.x = 12.0f;                                                                                               \
        size2.y = 12.0f;                                                                                               \
        Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&size2, (Vec2A *)&group, maxValue, 3, 0, partTint.word, 1, 15,   \
            true, Shade(partTint));                                                                                    \
        valuePos.x -= 82.0f;                                                                                           \
        valuePos.y += 2.0f;                                                                                            \
        size2.x = 12.0f;                                                                                               \
        size2.y = 12.0f;                                                                                               \
        Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&size2, (Vec2A *)&valuePos, value, 3, 0, partTint.word, 1, 15,   \
            true, Shade(partTint));                                                                                    \
        Layout_ShowPartNamed(mainLayout, gaugePart, false);                                                            \
        Pos partPos(0.0f, 0.0f);                                                                                       \
        Layout_ReadPartPos(mainLayout, gaugePart, partPos);                                                            \
        LayoutColor gaugeColor = Layout_GetPartColorNamed(mainLayout, gaugePart);                                      \
        float rate = maxValue <= 0 ? 0.0f : (float)value / (float)maxValue;                                            \
        DrawGauge(&menu->gauges[index], rate, partPos, gaugeColor);                                                    \
    }

#define DRAW_SERVANT_GAUGE(index, maxField, field, numberPart, gaugePart)                                              \
    {                                                                                                                  \
        int maxValue = servant->maxField, value = servant->field;                                                      \
        Pos size2;                                                                                                     \
        Pos group(0.0f, 0.0f);                                                                                         \
        Layout_ReadPartPos(mainLayout, numberPart, group);                                                             \
        Pos valuePos(group);                                                                                           \
        LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, numberPart);                                       \
        size2.x = group.x - 42.0f;                                                                                     \
        size2.y = group.y;                                                                                             \
        DrawSlash(menu, index, size2, partTint);                                                                       \
        group.x += -28.0f;                                                                                             \
        group.y += 2.0f;                                                                                               \
        size2.x = 12.0f;                                                                                               \
        size2.y = 12.0f;                                                                                               \
        Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&size2, (Vec2A *)&group, maxValue, 3, 0, partTint.word, 1, 15,   \
            true, Shade(partTint));                                                                                    \
        valuePos.x -= 82.0f;                                                                                           \
        valuePos.y += 2.0f;                                                                                            \
        size2.x = 12.0f;                                                                                               \
        size2.y = 12.0f;                                                                                               \
        Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&size2, (Vec2A *)&valuePos, value, 3, 0, partTint.word, 1, 15,   \
            true, Shade(partTint));                                                                                    \
        Layout_ShowPartNamed(mainLayout, gaugePart, false);                                                            \
        Pos partPos(0.0f, 0.0f);                                                                                       \
        Layout_ReadPartPos(mainLayout, gaugePart, partPos);                                                            \
        LayoutColor gaugeColor = Layout_GetPartColorNamed(mainLayout, gaugePart);                                      \
        float rate = maxValue <= 0 ? 0.0f : (float)value / (float)maxValue;                                            \
        DrawGauge(&menu->gauges[index], rate, partPos, gaugeColor);                                                    \
    }

void MainMenu_Draw(MainMenu *menu)
{
#ifdef CCC_PORT
    WidePlace page(LABEL_MENU);
#endif
    if (menu->equipRequested == 1) {
        Info floor;
        *(AssetSelection *)&floor = SgList_GetCurrent();
        Layout *textLayout = &menu->textLayout;
        Layout_ShowPartNamed(textLayout, s_main_comp, false);
        Layout_ShowPartNamed(textLayout, s_main_trigger, false);
        Layout_ShowPartNamed(textLayout, s_main_sgno, false);
        int unlocked = floor.unlocked, busy = floor.cleared;
        Layout *mainLayout = &menu->mainLayout;
        if (unlocked == 1 && !busy) {
            int priority = Layout_GetPartPriorityNamed(textLayout, g_MainMenuMainTrigger00Part) + 1;
            Layout_SetPartPriorityNamed(textLayout, s_main_comp, priority);
            Layout_SetPartPriorityNamed(textLayout, s_main_trigger, priority);
            Layout_SetPartPriorityNamed(textLayout, s_main_sgno, priority);
            Layout_ShowPartNamed(textLayout, s_main_trigger, true);
            Layout_ShowPartNamed(textLayout, s_main_sgno, true);
            int openLevel = floor.level;
            switch (openLevel) {
            case 0:
                Layout_SetPartNamed(textLayout, s_main_sgno, 0x12C0035);
                break;
            case 1:
                Layout_SetPartNamed(textLayout, s_main_sgno, 0x12C002D);
                break;
            case 2:
                Layout_SetPartNamed(textLayout, s_main_sgno, 0x12C002E);
                break;
            case 3:
                Layout_SetPartNamed(textLayout, s_main_sgno, 0x12C002F);
                Layout_ShowPartNamed(textLayout, s_main_comp, true);
                break;
            }
            int group = floor.group;
            int id = FirstTextOfGroup(group);
            id *= 10;
            int emptyText = 9;
            int text1 = openLevel > 0 ? id : -1;
            int text2 = openLevel >= 2 ? id + 1 : -1;
            int text3 = openLevel >= 3 ? id + 2 : -1;
            MainMenu_DrawTextAtPart(menu, text1, emptyText, s_main_sg1);
            MainMenu_DrawTextAtPart(menu, text2, emptyText, s_main_sg2);
            MainMenu_DrawTextAtPart(menu, text3, emptyText, s_main_sg3);
        }
        {
            Addr part = Layout_FindPart(mainLayout, s_main_cgr_01);
            LayoutColor partColor = Layout_GetPartColor(mainLayout, part);
            if (Flag_Get(0x43)) {
                partColor.rgba[0] = 0x1E;
                partColor.rgba[1] = 0x5A;
                partColor.rgba[2] = 0x52;
                Layout_SetPartColor(mainLayout, part, partColor);
            }
        }
        Layout_Draw(mainLayout);
        if (unlocked == 1 && !busy) {
            Layout_Draw(textLayout);
            if (SgPack_IsLoaded()) {
                Surface_SetResource(&menu->sgImage, SgPack_GetImage());
                int width = menu->sgImage.width, height = menu->sgImage.height;
                Pos partPos;
                Layout_ReadPartPos(textLayout, g_MainMenuMainTrigger00Part, partPos);
                partPos.x -= (float)(width >> 1);
                partPos.y -= (float)(height >> 1);
                *(Pos *)&menu->sgImage.pos = partPos;
                menu->sgImage.priority = Layout_GetPartPriorityNamed(textLayout, g_MainMenuMainTrigger00Part);
                LayoutColor partTint = Layout_GetPartColorNamed(textLayout, g_MainMenuMainTrigger00Part);
                SetFade(menu->sgImage, partTint.word);
                Surface_Draw(&menu->sgImage);
            }
        }
        if (MainMenuPacks_IsLoaded()) {
            Pos partPos;
            Layout_ReadPartPos(mainLayout, g_MainMenuMainServantImgPart, partPos);
            Surface_SetResource(&menu->partnerImage, MainMenuPacks_GetPartnerImage());
            *(Pos *)&menu->partnerImage.pos = partPos;
            menu->partnerImage.priority = Layout_GetPartPriorityNamed(mainLayout, g_MainMenuMainServantImgPart);
            LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, g_MainMenuSharNo0001Part);
            menu->partnerImage.color = partTint.word;
            Surface_Draw(&menu->partnerImage);
            {
                Pos partPos;
                Layout_ReadPartPos(mainLayout, g_MainMenuMainMasterImgPart, partPos);
                Surface_SetResource(&menu->playerImage, MainMenuPacks_GetPlayerImage());
                *(Pos *)&menu->playerImage.pos = partPos;
                menu->playerImage.priority = Layout_GetPartPriorityNamed(mainLayout, g_MainMenuMainMasterImgPart);
                LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, g_MainMenuSharNo0002Part);
                menu->playerImage.color = partTint.word;
                Surface_Draw(&menu->playerImage);
            }
        }
        {
            LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, g_MainMenuSharNo0100Part);
            int money = g_Save.money;
            int openLevel = Number_CountDigits(money);
            Pos size(19.0f, 19.0f);
            Pos partPos(0.0f, 0.0f);
            Layout_ReadPartPos(mainLayout, g_MainMenuSharNo0100Part, partPos);
            partPos.x -= (float)openLevel * size.x - size.y;
            Number_DrawEx(g_MainMenuDigits, (Vec2A *)&size, (Vec2A *)&partPos, money, openLevel - 1, 0, partTint.word,
                1, 15, false, 0);
            Pos moneyOffset((float)-openLevel * 11.0f + 6.0f, 0.0f);
            Layout_SetPartOffsetNamed(mainLayout, g_MainMenuMainMoneyPart, (const Vec2 *)&moneyOffset);
        }
        {
            LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, g_MainMenuFont00Part);
            Pos partPos(0.0f, 0.0f);
            Layout_ReadPartPos(mainLayout, g_MainMenuFont00Part, partPos);
            partPos.x -= 8.0f;
            Pos size(15.0f, 15.0f);
            int id = menu->selection;
            if (id == 1 && Flag_Get(0x43))
                id = 5;
            Layout_DrawText(mainLayout, (const Vec2 *)&partPos, (const Vec2 *)&size,
                (const char *)Chunk_Find(&menu->text, id), partTint.word, 0, 3);
        }
        Chara *party = (Chara *)&g_Save.startFlags;
        Stat *servant = &party->servant;
        Para *master = &party->master;
        DRAW_SERVANT_GAUGE(0, maxHp, hp, g_MainMenuSharNo0000Part, g_MainMenuMainHpGatePart)
        DRAW_SERVANT_GAUGE(1, maxMp, mp, g_MainMenuSharNo0001Part2, g_MainMenuMainMpGage00Part)
        {
            int maxValue = master->maxMp, value = master->mp;
            Pos size2;
            Pos group(0.0f, 0.0f);
            Layout_ReadPartPos(mainLayout, g_MainMenuSharNo0002Part2, group);
            Pos valuePos(group);
            LayoutColor partTint = Layout_GetPartColorNamed(mainLayout, g_MainMenuSharNo0002Part2);
            size2.x = valuePos.x - 42.0f;
            size2.y = valuePos.y;
            DrawSlash(menu, 2, size2, partTint);
            Number_CountDigits(maxValue);
            group.x += -28.0f;
            group.y += 2.0f;
            size2.x = 12.0f;
            size2.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&size2, (Vec2A *)&group, maxValue, 3, 0, partTint.word, 1, 15,
                true, Shade(partTint));
            Number_CountDigits(value);
            valuePos.x -= 82.0f;
            valuePos.y += 2.0f;
            size2.x = 12.0f;
            size2.y = 12.0f;
            Number_DrawEx(g_MainMenuSmallDigits, (Vec2A *)&size2, (Vec2A *)&valuePos, value, 3, 0, partTint.word, 1, 15,
                true, Shade(partTint));
            Layout_ShowPartNamed(mainLayout, g_MainMenuMainMpGage01Part, false);
            Pos partPos(0.0f, 0.0f);
            Layout_ReadPartPos(mainLayout, g_MainMenuMainMpGage01Part, partPos);
            LayoutColor gaugeColor = Layout_GetPartColorNamed(mainLayout, g_MainMenuMainMpGage01Part);
            float rate = maxValue <= 0 ? 0.0f : (float)value / (float)maxValue;
            DrawGauge(&menu->gauges[2], rate, partPos, gaugeColor);
        }
    }
    MainMenu_PollPacks();
}

#undef DRAW_SERVANT_GAUGE

#undef DRAW_SERVANT_GAUGE

struct Pair {
    int a;
    float b;
};

FORCE_INLINE void StartMainPage(MainMenu *menu, int isSaved, Pair &next)
{
    if (next.a == -1) {
        MainMenu_ResetSelection(&menu->mainLayout);
        Layout_ResetParts(&menu->mainLayout);
        Layout_PlayMotion(&menu->mainLayout, 0, 1, 0);
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[i], true);
        Layout_PlayMotion(&menu->textLayout, 0, 1, 0);
        Layout_ClearFade(&menu->textLayout);
        switch (MainMenu_CountRoundTriggers(menu)) {
        case 0:
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[1], true);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[3], true);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[0], false);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[2], false);
            break;
        case 1:
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[0], true);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[3], true);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[1], false);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[2], false);
            break;
        case 2:
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[0], true);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[2], true);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[1], false);
            Layout_ShowPartNamed(&menu->textLayout, g_MainMenuTriggerParts[3], false);
            break;
        }
        next.a = 0;
        MainMenu_SetParam(&menu->state, (const MainMenuParams *)&next);
        MainMenu_SetPhase(&menu->state, 1);
        Se_Play(0);
    } else if (menu->saveFinished == isSaved)
        MainMenu_ResetAndReleaseEquip();
    else {
        next.a = 0;
        MainMenu_SetParam(&menu->state, (const MainMenuParams *)&next);
        MainMenu_SetPhase(&menu->state, 3);
    }
}

static inline void PlaySelectionMotion(MainMenu *menu, int selection, int moved)
{
    if (selection != menu->selection) {
        unsigned int limit = 1;
        int dir = -1, motion = -1;
        if (moved == limit)
            dir = 0;
        else if (moved == 2)
            dir = 1;
        int row = selection;
        switch (row) {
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
        menu->selection = row;
        Layout_PlayMotion(&menu->mainLayout, motion, 1, 0);
        menu->moveDir = dir;
    }
}

void MainMenu_UpdateMain(MainMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        int one = 1;
        if (menu->equipRequested == one) {
            MainMenu_DisableFieldUi();
            Pair params = (*(Pair *)&menu->params);
            StartMainPage(menu, one, params);
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->mainLayout) == 1) {
            menu->f4D1 = 1;
            Layout_PlayMotion(&menu->mainLayout, 2, 1, 0);
            MainMenu_SetPhase(&menu->state, 2);
        }
        break;
    case 2:
        if (Layout_IsMotionStop(&menu->mainLayout) == 1)
            MainMenu_SetPhase(&menu->state, 3);
        break;
    case 3: {
        bool chosen = MenuInput_IsCirclePressed(-1);
        if (chosen) {
            int unit = 1;
            if (menu->selection == unit && Flag_Get(0x43))
                chosen = false;
            if (chosen)
                Se_Play(SE_CONFIRM);
            else
                Se_Play(SE_REFUSED);
        }
        if (chosen) {
            switch (menu->selection) {
            case 0:
                MainMenu_SetState(&menu->state, MainMenu_UpdateStatus_method, false);
                break;
            case 1:
                MainMenu_SetState(&menu->state, MainMenu_UpdateSg_method, false);
                break;
            case 2:
                MainMenu_SetState(&menu->state, MainMenu_UpdateEquip_method, false);
                break;
            case 3:
                MainMenu_SetState(&menu->state, MainMenu_UpdateItem_method, false);
                break;
            case 4:
                MainMenu_SetState(&menu->state, MainMenu_UpdateSave_method, false);
                break;
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            menu->f4D1 = 0;
            Layout_StartFadeOut(&menu->mainLayout, 1.0f, 0.25f);
            Layout_StartFadeOut(&menu->textLayout, 1.0f, 0.25f);
            MainMenu_SetPhase(&menu->state, 4);
            Se_Play(SE_CANCEL);
        } else {
            int selection = menu->selection;
#ifdef CCC_PORT
            // The chosen word is larger instead of having a symbol.
            MenuPointer_ReportMark(20.0f, 22.0f + selection * 23.0f);
#endif
            int direction = MenuInput_SelectUpDownWrap((Selection *)&selection, 4, 0);
            PlaySelectionMotion(menu, selection, direction);
        }
        break;
    }
    case 4:
        if (Layout_IsFadedOut(&menu->mainLayout) == 1) {
            menu->equipRequested = false;
            MainMenu_SetPhase(&menu->state, 0);
            Layout_ClearFade(&menu->mainLayout);
            Layout_ClearFade(&menu->textLayout);
            Pair params = (*(Pair *)&menu->params);
            params.a = -1;
            MainMenu_SetParam(&menu->state, (const MainMenuParams *)&params);
            MainMenu_CloseStub(&menu->mainLayout);
            MainMenu_EnableFieldUi();
            GameState_Set(0);
            SgPack_Release();
            MainMenuPacks_Release();
            Equip_ReleasePack();
        }
        break;
    }
    MainMenu_UpdateLayout(&menu->mainLayout);
}

void MainMenu_InitGlobal(void)
{
    MainMenu_Ctor(&g_MainMenu);
    __record_needed_destruction(&g_MainMenuDtorNode);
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
        MainMenuPacks_Poll((Addr)g_MainMenuPacks);
}

char *MainMenu_MakeSgPakName(AssetSelection *assetSelection)
{
    AssetSelection *selection = assetSelection;
    Addr charaCode = (Addr)SgEntry_GetCharaCode(selection->group);
    if (charaCode) {
        int level = selection->level;
        if (level >= 0 && level < 4) {
            memset(g_MainMenuSgPakName, 0, 0x80);
            sprintf(g_MainMenuSgPakName, s_pack_mainmenu_sg_s_02d, charaCode, level);
            return g_MainMenuSgPakName;
        }
    }
    return 0;
}

char *MainMenu_MakeSgTxbPath(AssetSelection *assetSelection)
{
    AssetSelection *selection = assetSelection;
    Addr charaCode = (Addr)SgEntry_GetCharaCode(selection->group);
    if (charaCode) {
        int level = selection->level;
        if (level >= 0 && level < 4) {
            memset(g_MainMenuSgTxbPath, 0, 0x80);
            sprintf(g_MainMenuSgTxbPath, s_interface_mainmenu_main_sg_s_02d_txb, charaCode, level);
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

void MainMenu_CallState(const void *f, MainMenu *mainMenu)
{
    if (HAS_METHOD(f))
        CALL_METHOD(mainMenu, f);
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
    struct CtorView stateRef, updateMain;
    LayoutSet_Ctor((Layout *)menu);
    Layout_Init(&menu->mainLayout);
    Layout_Init(&menu->textLayout);
    __vec_new(&menu->slashes, 3, 0x50, Surface_Ctor);
    Surface_Ctor(&menu->partnerImage);
    Surface_Ctor(&menu->playerImage);
    Surface_Ctor(&menu->sgImage);
    __vec_new(&menu->gauges, 3, 0x40, Gauge_Ctor);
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
    updateMain = MainMenu_UpdateMain_method2;
    stateRef = updateMain;
    MainMenu_SetStateRef((ScreenState *)&menu->state, (const ScreenStateFunc *)&stateRef, 0);
    return menu;
}

void MainMenu_UpdateDigits(MainMenu *menu)
{
    MainMenu_CallState(&menu->state, menu);
    Layout_Update(&menu->textLayout);
    MainMenu_UpdateWidgets((Layout *)menu);
    if (menu->equipRequested == 1) {
        short *stats = &g_Save.masterId;
        int value = stats[1];
        Layout *layout = &menu->mainLayout;
        Addr part = Layout_FindPart(layout, s_main_no_00_01);
        int tens = value / 10;
        if (tens < 0)
            tens = 0;
        else if (tens >= 10)
            tens = 9;
        Layout_SetPart(layout, part, (Addr)g_MainMenuDigitImages[tens]);
        if (!tens) {
            LayoutColor dim;
            dim.rgba[3] = 150;
            Layout_MulPartAlpha(layout, part, dim);
        } else {
            LayoutColor opaque;
            opaque.rgba[3] = 255;
            Layout_MulPartAlpha(layout, part, opaque);
        }
        Layout_SetPartNamed(layout, s_main_no_00_00, (Addr)(g_MainMenuDigitImages[value % 10]));
    }
    MainMenuPacks_Update();
    SgPack_Update();
}
