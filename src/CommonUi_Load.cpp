#include "game/vec.h"
#include "game/common_ui_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/item_param_funcs.h"
#include "game/mob_funcs.h"
#include "game/sound_funcs.h"
#include "game/select_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/file_funcs.h"
#include "game/move_select_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

struct Layout;
extern "C" {
int LayoutScript_GetPartPriorityNamed(Layout *, const char *);
void LayoutScript_SetPartPriorityNamed(Layout *, const char *, int);
void LayoutScript_ShowPartNamed(Layout *, const char *, int);
void *MotionPak_Load(const char *, int);
extern void *g_CommonMotionPaks[2];
extern int g_CommonUiSounds[1];
extern void *g_Sound;
extern const char s_noiz[1];
extern const char s_interface_cmn_i_con_txb[1];
extern const char s_interface_cmn_arrow_txb[1];
extern const char s_interface_cmn_arrow2_txb[1];
extern const char s_interface_cmn_i_bpt_txb[1];
extern const char s_interface_cmn_i_log_txb[1];
extern const char s_interface_cmn_i_con_name_txb[1];
extern const char s_interface_cmn_i_con_win_dat[1];
extern const char s_interface_cmn_i_con_sen_dat[1];
extern const char s_interface_cmn_i_con_pla_dat[1];
extern const char s_interface_cmn_i_log_dat[1];
extern const char s_interface_cmn_arrow_dat[1];
extern const char s_interface_cmn_arrow2_dat[1];
extern const char s_interface_cmn_UI001_mob[1];
extern const char s_interface_cmn_i_log_mob[1];
extern const char s_obj_cmn_0000_dat[1];
extern const char s_chr_cmn_0000_mob[1];
extern const char s_chr_cmn_0001_mob[1];
extern const char s_chr_cmn_proc_dat[1];
extern const char s_chr_cmn_base00_psp_Im[1];
extern const char s_chr_cmn_base01_psp_Im[1];
}

void CommonUi_Load(void)
{
    Vec3A zero;
    Vec3A v;
    Vec3A *pv = &v;
    v.x = 240.0f;
    v.y = 136.0f;
    v.z = 0.0f;
    TexBank_Load((char *)s_interface_cmn_i_con_txb, 0x10, 0);
    TexBank_Load((char *)s_interface_cmn_arrow_txb, 0x11F, 0);
    TexBank_Load((char *)s_interface_cmn_arrow2_txb, 0x120, 0);
    TexBank_Load((char *)s_interface_cmn_i_bpt_txb, 0x121, 0);
    TexBank_Load((char *)s_interface_cmn_i_log_txb, 0x10D, 0);
    TexBank_Load((char *)s_interface_cmn_i_con_name_txb, 0x1C2, 0);
    LayoutRes_Load(s_interface_cmn_i_con_win_dat, 0x20, (void *)1);
    LayoutRes_Load(s_interface_cmn_i_con_sen_dat, 0x23, (void *)1);
    LayoutRes_Load(s_interface_cmn_i_con_pla_dat, 0x24, (void *)1);
    LayoutRes_Load(s_interface_cmn_i_log_dat, 0x25, (void *)1);
    LayoutRes_Load(s_interface_cmn_arrow_dat, 0x34, (void *)1);
    LayoutRes_Load(s_interface_cmn_arrow2_dat, 0x35, (void *)1);
    Mob_MoveRootParts((Script *)LayoutRes_Get(0x20, 1), pv);
    Mob_MoveRootParts((Script *)LayoutRes_Get(0x23, 1), pv);
    Mob_MoveRootParts((Script *)LayoutRes_Get(0x24, 1), pv);
    Mob_MoveRootParts((Script *)LayoutRes_Get(0x25, 1), pv);
    Mob_SetPartPriority((Script *)LayoutRes_Get(0x20, 1), 0, 1);
    Mob_SetPartPriority((Script *)LayoutRes_Get(0x20, 1), 1, 2);
    Mob_SetPartPriority((Script *)LayoutRes_Get(0x20, 1), 2, 2);
    Mob_SetPartPriority((Script *)LayoutRes_Get(0x20, 1), 3, 3);
    Mob_SetFrame((Script *)LayoutRes_Get(0x20, 1), 0x10);
    Mob_SetFrame((Script *)LayoutRes_Get(0x23, 1), 0x10);
    Mob_SetFrame((Script *)LayoutRes_Get(0x24, 1), 0x10);
    Mob_SetFrame((Script *)LayoutRes_Get(0x34, 1), 0x11F);
    Mob_SetFrame((Script *)LayoutRes_Get(0x35, 1), 0x120);
    Mob_SetFrame((Script *)LayoutRes_Get(0x25, 1), 0x10D);
    Layout *l = (Layout *)LayoutRes_Get(0x20, 1);
    int frame = LayoutScript_GetPartPriorityNamed(l, s_noiz);
    LayoutScript_SetPartPriorityNamed((Layout *)LayoutRes_Get(0x20, 1), s_noiz, frame + 1);
    LayoutScript_ShowPartNamed((Layout *)LayoutRes_Get(0x20, 1), s_noiz, 0);
    l = (Layout *)LayoutRes_Get(0x34, 1);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    Mob_MoveRootParts((Script *)l, &zero);
    Mob_SetPartFlags((Script *)LayoutRes_Get(0x34, 1), 0x200);
    l = (Layout *)LayoutRes_Get(0x35, 1);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    Mob_MoveRootParts((Script *)l, &zero);
    Mob_SetPartFlags((Script *)LayoutRes_Get(0x35, 1), 0x200);
    ResTable_Add(s_interface_cmn_UI001_mob, 0);
    ResTable_Add(s_interface_cmn_i_log_mob, 0x10);
    ItemParam_Load();
    MoveSelect_LoadAssets();
    Select_LoadAssets();
    FieldObj_LoadScript(s_obj_cmn_0000_dat, 0);
    for (int i = 0; i < 1; i++)
        g_CommonUiSounds[i] = 0;
    g_CommonMotionPaks[0] = MotionPak_Load(s_chr_cmn_0000_mob, 0);
    g_CommonMotionPaks[1] = MotionPak_Load(s_chr_cmn_0001_mob, 0);
    File_Load(s_chr_cmn_proc_dat, 0, 0, -1, 0, 0);
    Sound_LoadBank((Sound *)g_Sound, 0);
    Sound_LoadBank((Sound *)g_Sound, 1);
    Sound_LoadBank((Sound *)g_Sound, 3);
    File_Load(s_chr_cmn_base00_psp_Im, 0, 0, -1, 0, 0);
    File_Load(s_chr_cmn_base01_psp_Im, 0, 0, -1, 0, 0);
}
