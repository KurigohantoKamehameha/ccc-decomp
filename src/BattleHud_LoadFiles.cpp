#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/panel_surface.h"
extern "C" {
int LayoutRes_Load(const char *, int, int);
int ResTable_Add(const char *, int);
int TexBank_Load(const char *, int, int);
void FileBuf_Load(void *, const char *);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetFlags(Layout *, int);
int Layout_SetPartNamed(Layout *, const char *, int);
void Layout_SetPartPriorityNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Surface_SetResource(Surface *, int);
void Layout_SetPriority(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
void Layout_Update(Layout *);
int Layout_FindPartIndex(Layout *, int);
int ServantSkill_Count(int, int);
void Layout_ShowPart(Layout *, int, bool);
void *memset(void *, int, unsigned int);
int Battle_IsAutoBattle(void);
void Layout_SetPart(Layout *, int, int);
void MenuIndicator_Init(Layout *);
void Layout_SetLayer(Layout *, int);
extern const char s_icon[1], s_list_font[1], s_list_no_00[1], s_stock[1], s_damage_pc[1], s_damage_enm[1],
    s_help_icon[1], s_shar_32x32_00[1], s_chain_pc[1], s_chain_no_pc[1], s_chain_enm[1], s_chain_no_enm[1],
    s_battle_interface_btl_menu_dat[1], s_battle_interface_btl_skill_window_dat[1],
    s_battle_interface_btl_dmg_00_dat[1], s_battle_interface_btl_dmg_01_dat[1], s_battle_interface_btl_even_dat[1],
    s_battle_interface_btl_hel_00_dat[1], s_battle_interface_btl_hel_01_dat[1], s_battle_interface_matrix_dir_02_dat[1],
    s_battle_interface_btl_brk_00_dat[1], s_battle_interface_btl_chain_dat[1], s_battle_interface_btl_menu_mob[1],
    s_battle_interface_btl_menu_txb[1], s_battle_interface_matrix_dir_02_txb[1], s_battle_interface_btl_msg_bin[1],
    s_battle_interface_btl_warning_00_dat[1], s_battle_interface_btl_warning_00_txb[1], s_shar_32x32_07[1],
    s_btl_fgt_00[1], s_btl_fgt_01[1], s_btl_fgt_02[1], s_btl_no_01_01[1], s_btl_no_01_02[1], s_btl_no_01_03[1],
    s_btl_no_01_04[1], s_btl_no_01_05[1], s_btl_no_01_06[1], s_btl_no_bg01[1], s_btl_no_bg02[1], s_btl_no_bg03[1],
    s_btl_no_bg04[1], s_btl_no_bg05[1], s_btl_no_bg06[1], s_btl_sign_00[1], s_shar_32x32_01[1], s_btl_cgrbg_00_01[1],
    s_btl_cgrbg_00_02[1], s_btl_cgrbg_00_03[1], s_btl_cgrbg_00_04[1], s_btl_cgrbg_00_05[1], s_btl_cgrbg_00_06[1],
    s_btl_cgrbg_01_01[1], s_btl_cgrbg_01_02[1], s_btl_cgrbg_01_03[1], s_btl_cgrbg_01_04[1], s_btl_cgrbg_01_05[1],
    s_btl_cgrbg_01_06[1], s_btl_csr_00[1], s_cdc_icon_pc[1], s_cdc_bg_pc[1], s_cdc_icon_enm[1], s_cdc_bg_enm[1],
    s_hp_gage_pc[1], s_mp_gage_pc[1], s_hp_gage_enm[1], s_skl_bg[1], s_csr[1], s_mp[1], s_shar_32x32_02[1],
    s_btl_spt_bg[1];
extern int g_BattleHudCmdPartNames[5], g_BattleHudCmdParts[5], g_LayoutHidden, g_ResultSe;
}

extern "C" void BattleHud_LoadFiles(BattleHud *hud)
{
    LayoutRes_Load(s_battle_interface_btl_menu_dat, 0x7D0, 1);
    LayoutRes_Load(s_battle_interface_btl_skill_window_dat, 0x7D1, 1);
    LayoutRes_Load(s_battle_interface_btl_dmg_00_dat, 0x7D2, 1);
    LayoutRes_Load(s_battle_interface_btl_dmg_01_dat, 0x7D3, 1);
    LayoutRes_Load(s_battle_interface_btl_even_dat, 0x7D5, 1);
    LayoutRes_Load(s_battle_interface_btl_hel_00_dat, 0x7D6, 1);
    LayoutRes_Load(s_battle_interface_btl_hel_01_dat, 0x7D7, 1);
    LayoutRes_Load(s_battle_interface_matrix_dir_02_dat, 0x7DB, 1);
    LayoutRes_Load(s_battle_interface_btl_brk_00_dat, 0x7DC, 1);
    LayoutRes_Load(s_battle_interface_btl_chain_dat, 0x7DD, 1);
    ResTable_Add(s_battle_interface_btl_menu_mob, 0x7D0);
    TexBank_Load(s_battle_interface_btl_menu_txb, 0x1F4, 0);
    TexBank_Load(s_battle_interface_matrix_dir_02_txb, 0x1F9, 0);
    FileBuf_Load(hud->text, s_battle_interface_btl_msg_bin);
    Battle *b = Battle_Get();
    if (b && b->turnLimit > 0) {
        LayoutRes_Load(s_battle_interface_btl_warning_00_dat, 0x7D8, 1);
        TexBank_Load(s_battle_interface_btl_warning_00_txb, 0x1F6, 0);
    }
    Layout_Setup(&hud->cmdLayout, 0x7D0, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->supportLayout, 0x7D1, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->damageLayouts[0], 0x7D2, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->damageLayouts[1], 0x7D3, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->evenLayout, 0x7D5, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->recoveryLayouts[0], 0x7D6, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->recoveryLayouts[1], 0x7D7, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&hud->l3C0, 0x7DB, 0x7D0, 0x1F9, 1, 1);
    Layout_Setup(&hud->l420, 0x7DC, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&hud->l420, g_LayoutHidden);
    Layout_Setup(&hud->helpLayout, 0x7DD, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
    Layout_SetPartNamed(&hud->supportLayout, s_help_icon, 0x1340011);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_shar_32x32_07, 13);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_fgt_00, 14);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_fgt_01, 14);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_fgt_02, 14);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_01, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_02, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_03, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_04, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_05, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_01_06, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg01, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg02, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg03, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg04, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg05, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_no_bg06, 8);
    Layout_SetPartPriorityNamed(&hud->cmdLayout, s_btl_sign_00, 7);
    Layout_ShowPartNamed(&hud->helpLayout, s_damage_pc, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_damage_enm, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_pc, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_pc, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_enm, false);
    Layout_ShowPartNamed(&hud->helpLayout, s_chain_no_enm, false);
    for (int xi = 0; xi < 2; xi++) {
        Surface *p = (Surface *)&hud->damageSurfaces[xi];
        p->priority = 7;
        p->enabled = 1;
        Surface_SetResource(p, 0x1F40096);
    }
    if (b && b->turnLimit > 0) {
        Layout_Setup(&hud->turnLimitLayout, 0x7D8, 0x7D0, 0x1F6, 1, 1);
        Layout_SetPriority(&hud->turnLimitLayout, 13);
        Layout_PlayMotion(&hud->turnLimitLayout, 9, 1, 0);
        Layout_Update(&hud->turnLimitLayout);
    }
    Layout_PlayMotion(&hud->supportLayout, 6, 1, 0);
    Layout_Update(&hud->supportLayout);
    for (int xi = 0; xi < 5; xi++)
        g_BattleHudCmdParts[xi] = Layout_FindPartIndex(&hud->cmdLayout, g_BattleHudCmdPartNames[xi]);
    hud->cmdPanelKind = -1;
    hud->f71C = 0;
    hud->helpVisible = 0;
    hud->resultVisible = 0;
    hud->cmdPanelVisible = 0;
    int xi = 0;
    while (xi < 5) {
        hud->blinkOn[xi] = 0;
        hud->blinkTimer[xi] = 0.0f;
        xi++;
    }
    hud->supportFlags = 0;
    hud->evenVisible = 0;
    hud->resultState = -1;
    hud->vsStep = -1;
    hud->vsLoaded = 0;
    hud->cmdPanelFlags = 0;
    hud->logFadeFrame = 0;
    hud->logFadeState = -1;
    hud->turnCountVisible = 1;
    hud->cmdPanelRequest = 0;
    hud->newSkill = -1;
    hud->skillCount = ServantSkill_Count(0, 0);
    hud->levelUps = 0;
    Layout_ShowPart(&hud->cmdLayout, g_BattleHudCmdParts[0], false);
    Layout_ShowPart(&hud->cmdLayout, g_BattleHudCmdParts[1], false);
    Layout_ShowPart(&hud->cmdLayout, g_BattleHudCmdParts[2], false);
    hud->revealIndex = 0;
    hud->foeCmdCount = 0;
    hud->revealing = 0;
    hud->logLevel = -1;
    hud->logFrame = 0;
    hud->logId = -1;
    for (int xi = 0; xi < 2; xi++) {
        memset(&hud->damageMarkers[xi], 0, 32);
        memset(&hud->recoveryMarkers[xi], 0, 32);
        hud->logSlots[xi].b = -1;
        hud->logSlots[xi].a = -1;
        hud->logSlots[xi].c = 0;
        hud->logSlots[xi].d = -1;
        hud->logSlots[xi].e = 0;
        hud->logTurns[xi].id = -1;
        hud->logTurns[xi].state = 0;
        hud->logTurns[xi].time = 0;
    }
    for (int xi = 0; xi < 6; xi++) {
        hud->supportMarks[xi].on = 0;
        hud->supportMarks[xi].time = 0;
    }
    Layout_ShowPart(&hud->cmdLayout, 0x26, Battle_IsAutoBattle() == 0);
    Layout_SetPartNamed(&hud->cmdLayout, s_shar_32x32_01, 0x134000C);
    Layout_SetPartNamed(&hud->cmdLayout, s_shar_32x32_07, 0x134000C);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_01, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_02, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_03, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_04, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_05, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_00_06, 0x1F4001D);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_01, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_02, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_03, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_04, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_05, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_cgrbg_01_06, 0x1F4001E);
    Layout_SetPartNamed(&hud->cmdLayout, s_btl_csr_00, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_icon_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_bg_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_icon_enm, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_cdc_bg_enm, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_hp_gage_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_mp_gage_pc, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_hp_gage_enm, -1);
    Layout_SetPartNamed(&hud->cmdLayout, s_skl_bg, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_csr, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_icon, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_list_font, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_stock, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_mp, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_list_no_00, -1);
    Layout_SetPartNamed(&hud->supportLayout, s_shar_32x32_00, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_shar_32x32_01, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_shar_32x32_02, 0x134000C);
    Layout_SetPartNamed(&hud->supportLayout, s_btl_spt_bg, 0x1090000);
    Layout_SetPart(&hud->evenLayout, 3, 0x134000C);
    Layout_SetPartNamed(&hud->helpLayout, s_skl_bg, 0x134000C);
    MenuIndicator_Init(&hud->indicator);
    Layout_SetLayer(&hud->indicator, 0);
    Layout_SetPriority(&hud->indicator, 15);
    g_ResultSe = -1;
    hud->resultTimer = 0;
}
