#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"


struct LocalSurface { char p0[0x28]; int f28; char p2C[0xC]; int f38; char p3C[0x14]; };
struct BattleHudView : BattleHud { unsigned char *P7() { return f7CC; }     void Cz(int i) { *(i + f7CC) = 0; }     void Cl(int i) { f7CC[i] = 0; }     void Cm(int i) { f7D4[i] = 0.0f; f7CC[i] = 0; } };
extern "C" { int LayoutRes_Load(const char *, int, int); int ResTable_Add(const char *, int); int TexBank_Load(const char *, int, int); void FileBuf_Load(void *, const char *); void Layout_Setup(Layout *, int, int, int, int, int); void Layout_SetFlags(Layout *, int); int Layout_SetPartNamed(Layout *, const char *, int); void Layout_SetPartPriorityNamed(Layout *, const char *, int); void Layout_ShowPartNamed(Layout *, const char *, bool); void Surface_SetResource(LocalSurface *, int); void Layout_SetPriority(Layout *, int); void Layout_PlayMotion(Layout *, int, int, int); void Layout_Update(Layout *); int Layout_FindPartIndex(Layout *, int); int ServantSkill_Count(int, int); void Layout_ShowPart(Layout *, int, bool); void *memset(void *, int, unsigned int); int Battle_IsAutoBattle(void); void Layout_SetPart(Layout *, int, int); void MenuIndicator_Init(Layout *); void Layout_SetLayer(Layout *, int);
extern const char s_icon[1], s_list_font[1], s_list_no_00[1], s_stock[1], s_damage_pc[1], s_damage_enm[1], s_help_icon[1], s_shar_32x32_00[1], s_chain_pc[1], s_chain_no_pc[1], s_chain_enm[1], s_chain_no_enm[1], s_battle_interface_btl_menu_dat[1], s_battle_interface_btl_skill_window_dat[1], s_battle_interface_btl_dmg_00_dat[1], s_battle_interface_btl_dmg_01_dat[1], s_battle_interface_btl_even_dat[1], s_battle_interface_btl_hel_00_dat[1], s_battle_interface_btl_hel_01_dat[1], s_battle_interface_matrix_dir_02_dat[1], s_battle_interface_btl_brk_00_dat[1], s_battle_interface_btl_chain_dat[1], s_battle_interface_btl_menu_mob[1], s_battle_interface_btl_menu_txb[1], s_battle_interface_matrix_dir_02_txb[1], s_battle_interface_btl_msg_bin[1], s_battle_interface_btl_warning_00_dat[1], s_battle_interface_btl_warning_00_txb[1], s_shar_32x32_07[1], s_btl_fgt_00[1], s_btl_fgt_01[1], s_btl_fgt_02[1], s_btl_no_01_01[1], s_btl_no_01_02[1], s_btl_no_01_03[1], s_btl_no_01_04[1], s_btl_no_01_05[1], s_btl_no_01_06[1], s_btl_no_bg01[1], s_btl_no_bg02[1], s_btl_no_bg03[1], s_btl_no_bg04[1], s_btl_no_bg05[1], s_btl_no_bg06[1], s_btl_sign_00[1], s_shar_32x32_01[1], s_btl_cgrbg_00_01[1], s_btl_cgrbg_00_02[1], s_btl_cgrbg_00_03[1], s_btl_cgrbg_00_04[1], s_btl_cgrbg_00_05[1], s_btl_cgrbg_00_06[1], s_btl_cgrbg_01_01[1], s_btl_cgrbg_01_02[1], s_btl_cgrbg_01_03[1], s_btl_cgrbg_01_04[1], s_btl_cgrbg_01_05[1], s_btl_cgrbg_01_06[1], s_btl_csr_00[1], s_cdc_icon_pc[1], s_cdc_bg_pc[1], s_cdc_icon_enm[1], s_cdc_bg_enm[1], s_hp_gage_pc[1], s_mp_gage_pc[1], s_hp_gage_enm[1], s_skl_bg[1], s_csr[1], s_mp[1], s_shar_32x32_02[1], s_btl_spt_bg[1];
extern int g_BattleHudCmdPartNames[5], g_BattleHudCmdParts[5], g_LayoutHidden, g_ResultSe; }
extern "C" void BattleHud_LoadFiles(BattleHudView *s)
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
    FileBuf_Load(s->f710, s_battle_interface_btl_msg_bin);
    Battle *b = Battle_Get();
    if (b && b->fBC > 0)
    {
        LayoutRes_Load(s_battle_interface_btl_warning_00_dat, 0x7D8, 1);
        TexBank_Load(s_battle_interface_btl_warning_00_txb, 0x1F6, 0);
    }
    Layout_Setup(&s->l0, 0x7D0, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l60, 0x7D1, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->lC0[0], 0x7D2, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->lC0[1], 0x7D3, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l1E0, 0x7D5, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l240[0], 0x7D6, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l240[1], 0x7D7, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l3C0, 0x7DB, 0x7D0, 0x1F9, 1, 1);
    Layout_Setup(&s->l420, 0x7DC, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&s->l420, g_LayoutHidden);
    Layout_Setup(&s->l480, 0x7DD, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&s->l480, g_LayoutHidden);
    Layout_SetPartNamed(&s->l60, s_help_icon, 0x1340011);
    Layout_SetPartPriorityNamed(&s->l0, s_shar_32x32_07, 13);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_fgt_00, 14);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_fgt_01, 14);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_fgt_02, 14);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_01_01, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_01_02, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_01_03, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_01_04, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_01_05, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_01_06, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_bg01, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_bg02, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_bg03, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_bg04, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_bg05, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_no_bg06, 8);
    Layout_SetPartPriorityNamed(&s->l0, s_btl_sign_00, 7);
    Layout_ShowPartNamed(&s->l480, s_damage_pc, false);
    Layout_ShowPartNamed(&s->l480, s_damage_enm, false);
    Layout_ShowPartNamed(&s->l480, s_chain_pc, false);
    Layout_ShowPartNamed(&s->l480, s_chain_no_pc, false);
    Layout_ShowPartNamed(&s->l480, s_chain_enm, false);
    Layout_ShowPartNamed(&s->l480, s_chain_no_enm, false);
    for (int xi = 0; xi < 2; xi++)
    {
        LocalSurface *p = (LocalSurface *)&s->f4E0[xi];
        p->f28 = 7;
        p->f38 = 1;
        Surface_SetResource(p, 0x1F40096);
    }
    if (b && b->fBC > 0)
    {
        Layout_Setup(&s->l300, 0x7D8, 0x7D0, 0x1F6, 1, 1);
        Layout_SetPriority(&s->l300, 13);
        Layout_PlayMotion(&s->l300, 9, 1, 0);
        Layout_Update(&s->l300);
    }
    Layout_PlayMotion(&s->l60, 6, 1, 0);
    Layout_Update(&s->l60);
    for (int xi = 0; xi < 5; xi++)
        g_BattleHudCmdParts[xi] = Layout_FindPartIndex(&s->l0, g_BattleHudCmdPartNames[xi]);
    s->f740 = -1;
    s->f71C = 0;
    s->f814 = 0;
    s->f745 = 0;
    s->f744 = 0;
    int xi = 0;
    while (xi < 5)
    {
        s->f7CC[xi] = 0;
        s->f7D4[xi] = 0.0f;
        xi++;
    }
    s->f7EC = 0;
    s->f748 = 0;
    s->f85C = -1;
    s->f90C = -1;
    s->f910 = 0;
    s->f83C = 0;
    s->fAD4 = 0;
    s->fAD8 = -1;
    s->fADC = 1;
    s->fAD0 = 0;
    s->f86C = -1;
    s->f870 = ServantSkill_Count(0, 0);
    s->f874 = 0;
    Layout_ShowPart(&s->l0, g_BattleHudCmdParts[0], false);
    Layout_ShowPart(&s->l0, g_BattleHudCmdParts[1], false);
    Layout_ShowPart(&s->l0, g_BattleHudCmdParts[2], false);
    s->f81C = 0;
    s->f818 = 0;
    s->f838 = 0;
    s->f88C = -1;
    s->f890 = 0;
    s->f894 = -1;
    for (int xi = 0; xi < 2; xi++)
    {
        memset(&s->f74C[xi], 0, 32);
        memset(&s->f78C[xi], 0, 32);
        s->f898[xi].b = -1;
        s->f898[xi].a = -1;
        s->f898[xi].c = 0;
        s->f898[xi].d = -1;
        s->f898[xi].e = 0;
        s->f8F0[xi].id = -1;
        s->f8F0[xi].state = 0;
        s->f8F0[xi].time = 0;
    }
    for (int xi = 0; xi < 6; xi++)
    {
        s->f8C0[xi].on = 0;
        s->f8C0[xi].time = 0;
    }
    Layout_ShowPart(&s->l0, 0x26, Battle_IsAutoBattle() == 0);
    Layout_SetPartNamed(&s->l0, s_shar_32x32_01, 0x134000C);
    Layout_SetPartNamed(&s->l0, s_shar_32x32_07, 0x134000C);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_00_01, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_00_02, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_00_03, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_00_04, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_00_05, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_00_06, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_01_01, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_01_02, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_01_03, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_01_04, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_01_05, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, s_btl_cgrbg_01_06, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, s_btl_csr_00, -1);
    Layout_SetPartNamed(&s->l0, s_cdc_icon_pc, -1);
    Layout_SetPartNamed(&s->l0, s_cdc_bg_pc, -1);
    Layout_SetPartNamed(&s->l0, s_cdc_icon_enm, -1);
    Layout_SetPartNamed(&s->l0, s_cdc_bg_enm, -1);
    Layout_SetPartNamed(&s->l0, s_hp_gage_pc, -1);
    Layout_SetPartNamed(&s->l0, s_mp_gage_pc, -1);
    Layout_SetPartNamed(&s->l0, s_hp_gage_enm, -1);
    Layout_SetPartNamed(&s->l0, s_skl_bg, 0x134000C);
    Layout_SetPartNamed(&s->l60, s_csr, -1);
    Layout_SetPartNamed(&s->l60, s_icon, -1);
    Layout_SetPartNamed(&s->l60, s_list_font, -1);
    Layout_SetPartNamed(&s->l60, s_stock, -1);
    Layout_SetPartNamed(&s->l60, s_mp, -1);
    Layout_SetPartNamed(&s->l60, s_list_no_00, -1);
    Layout_SetPartNamed(&s->l60, s_shar_32x32_00, 0x134000C);
    Layout_SetPartNamed(&s->l60, s_shar_32x32_01, 0x134000C);
    Layout_SetPartNamed(&s->l60, s_shar_32x32_02, 0x134000C);
    Layout_SetPartNamed(&s->l60, s_btl_spt_bg, 0x1090000);
    Layout_SetPart(&s->l1E0, 3, 0x134000C);
    Layout_SetPartNamed(&s->l480, s_skl_bg, 0x134000C);
    MenuIndicator_Init(&s->l920);
    Layout_SetLayer(&s->l920, 0);
    Layout_SetPriority(&s->l920, 15);
    g_ResultSe = -1;
    s->fAE0 = 0;
}
