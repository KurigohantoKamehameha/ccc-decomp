#include "game/addr.h"
#include "game/unsized.h"
#include "game/common_ui_funcs.h"
#include "game/common_ui_globals.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/item_param_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/layout_script_funcs.h"
#include "game/mob_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/move_select_funcs.h"
#include "game/res_table_funcs.h"
#include "game/select_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern int g_CommonUiSounds[UNSIZED];
extern const char s_noiz[], s_noiz[UNSIZED], s_interface_cmn_i_con_txb[UNSIZED], s_interface_cmn_arrow_txb[UNSIZED],
    s_interface_cmn_arrow2_txb[UNSIZED], s_interface_cmn_i_bpt_txb[UNSIZED], s_interface_cmn_i_log_txb[UNSIZED],
    s_interface_cmn_i_con_name_txb[UNSIZED], s_interface_cmn_i_con_win_dat[UNSIZED],
    s_interface_cmn_i_con_sen_dat[UNSIZED], s_interface_cmn_i_con_pla_dat[UNSIZED], s_interface_cmn_i_log_dat[UNSIZED],
    s_interface_cmn_arrow_dat[UNSIZED], s_interface_cmn_arrow2_dat[UNSIZED], s_interface_cmn_UI001_mob[UNSIZED],
    s_interface_cmn_i_log_mob[UNSIZED], s_obj_cmn_0000_dat[UNSIZED], s_chr_cmn_0000_mob[UNSIZED],
    s_chr_cmn_0001_mob[UNSIZED], s_chr_cmn_proc_dat[UNSIZED], s_chr_cmn_base00_psp_Im[UNSIZED],
    s_chr_cmn_base01_psp_Im[UNSIZED];
}

int CommonUi_GetMotionPak(int i)
{
    return g_CommonMotionPaks[i];
}

void CommonUi_ShowNoise(bool shows)
{
    LayoutScript_ShowPartNamed((Layout *)LayoutRes_Get(0x20, 1), (Addr)s_noiz, shows);
}

void CommonUi_Load(void)
{
    Vec3A zero;
    Vec3A center;
    Vec3A *centerPtr = &center;
    center.x = 240.0f;
    center.y = 136.0f;
    center.z = 0.0f;
    TexBank_Load((char *)s_interface_cmn_i_con_txb, 0x10, 0);
    TexBank_Load((char *)s_interface_cmn_arrow_txb, 0x11F, 0);
    TexBank_Load((char *)s_interface_cmn_arrow2_txb, 0x120, 0);
    TexBank_Load((char *)s_interface_cmn_i_bpt_txb, 0x121, 0);
    TexBank_Load((char *)s_interface_cmn_i_log_txb, 0x10D, 0);
    TexBank_Load((char *)s_interface_cmn_i_con_name_txb, 0x1C2, 0);
    LayoutRes_Load(s_interface_cmn_i_con_win_dat, 0x20, 1);
    LayoutRes_Load(s_interface_cmn_i_con_sen_dat, 0x23, 1);
    LayoutRes_Load(s_interface_cmn_i_con_pla_dat, 0x24, 1);
    LayoutRes_Load(s_interface_cmn_i_log_dat, 0x25, 1);
    LayoutRes_Load(s_interface_cmn_arrow_dat, 0x34, 1);
    LayoutRes_Load(s_interface_cmn_arrow2_dat, 0x35, 1);
    Mob_MoveRootParts(LayoutRes_Get(0x20, 1), centerPtr);
    Mob_MoveRootParts(LayoutRes_Get(0x23, 1), centerPtr);
    Mob_MoveRootParts(LayoutRes_Get(0x24, 1), centerPtr);
    Mob_MoveRootParts(LayoutRes_Get(0x25, 1), centerPtr);
    Mob_SetPartPriority(LayoutRes_Get(0x20, 1), 0, 1);
    Mob_SetPartPriority(LayoutRes_Get(0x20, 1), 1, 2);
    Mob_SetPartPriority(LayoutRes_Get(0x20, 1), 2, 2);
    Mob_SetPartPriority(LayoutRes_Get(0x20, 1), 3, 3);
    Mob_SetFrame(LayoutRes_Get(0x20, 1), 0x10);
    Mob_SetFrame(LayoutRes_Get(0x23, 1), 0x10);
    Mob_SetFrame(LayoutRes_Get(0x24, 1), 0x10);
    Mob_SetFrame(LayoutRes_Get(0x34, 1), 0x11F);
    Mob_SetFrame(LayoutRes_Get(0x35, 1), 0x120);
    Mob_SetFrame(LayoutRes_Get(0x25, 1), 0x10D);
    Layout *layout = (Layout *)LayoutRes_Get(0x20, 1);
    int frame = LayoutScript_GetPartPriorityNamed(layout, (Addr)s_noiz);
    LayoutScript_SetPartPriorityNamed((Layout *)LayoutRes_Get(0x20, 1), (Addr)s_noiz, frame + 1);
    LayoutScript_ShowPartNamed((Layout *)LayoutRes_Get(0x20, 1), (Addr)s_noiz, 0);
    layout = (Layout *)LayoutRes_Get(0x34, 1);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    Mob_MoveRootParts((Script *)layout, &zero);
    Mob_SetPartFlags(LayoutRes_Get(0x34, 1), 0x200);
    layout = (Layout *)LayoutRes_Get(0x35, 1);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    Mob_MoveRootParts((Script *)layout, &zero);
    Mob_SetPartFlags(LayoutRes_Get(0x35, 1), 0x200);
    ResTable_Add(s_interface_cmn_UI001_mob, 0);
    ResTable_Add(s_interface_cmn_i_log_mob, 0x10);
    ItemParam_Load();
    MoveSelect_LoadAssets();
    Select_LoadAssets();
    FieldObj_LoadScript(s_obj_cmn_0000_dat, 0);
    for (int i = 0; i < 1; i++)
        g_CommonUiSounds[i] = 0;
    g_CommonMotionPaks[0] = (Addr)MotionPak_Load(s_chr_cmn_0000_mob, 0);
    g_CommonMotionPaks[1] = (Addr)MotionPak_Load(s_chr_cmn_0001_mob, 0);
    File_Load(s_chr_cmn_proc_dat, 0, 0, -1, 0, 0);
    Sound_LoadBank(g_Sound, 0);
    Sound_LoadBank(g_Sound, 1);
    Sound_LoadBank(g_Sound, 3);
    File_Load(s_chr_cmn_base00_psp_Im, 0, 0, -1, 0, 0);
    File_Load(s_chr_cmn_base01_psp_Im, 0, 0, -1, 0, 0);
}
