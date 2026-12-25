#include "game/screen_state.h"
#include "game/sg_dir.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern const ScreenStateFunc SgDir_UpdateOpen_method;
extern const ScreenStateFunc SgDir_Unload_method;
extern char s_interface_sg_dir_sg_dir_all_dat[1];
extern char s_interface_sg_dir_sg_dir_mot_mob[1];
extern char s_interface_sg_dir_sg_dir_txb[1];

extern int g_SgDirText[2];

void SgDir_LoadAssets(SgDir *dir)
{
    int iVar1;

    if (dir->state.phase == 0) {
        g_SgDirText[0] = 0;
        g_SgDirText[1] = 0;
        iVar1 = (int)LayoutRes_Load(s_interface_sg_dir_sg_dir_all_dat, 0x428, (void *)1);
        if (((iVar1 == 0) || (iVar1 = (int)ResTable_Add(s_interface_sg_dir_sg_dir_mot_mob, 0x428), iVar1 == 0)) ||
            (iVar1 = TexBank_Load(s_interface_sg_dir_sg_dir_txb, 0x266, 0), iVar1 == 0)) {
            SgDir_SetState(&dir->state, SgDir_Unload_method, 0);
        } else {
            Sound_LoadBank((Sound *)g_Sound, 0xd);
            SgDir_SetState(&dir->state, SgDir_UpdateOpen_method, 0);
        }
    }
    return;
}
}
