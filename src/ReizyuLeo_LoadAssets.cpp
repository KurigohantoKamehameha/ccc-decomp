#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/reizyu_leo_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/task_globals.h"
#include "game/reizyu_leo_globals.h"

extern "C" {
extern char s_interface_reizyu_leo_rei_10_dat[1];
extern char s_interface_reizyu_leo_rei_10_mot_mob[1];
extern char s_interface_reizyu_leo_rei_10_txb[1];

int ReizyuLeo_LoadAssets(int param_1)
{
    int iVar1;
    int iVar2;

    Task_Ctor((Task *)param_1, 0);
    iVar2 = param_1 + 0x50;
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&ReizyuLeo_vtable;
    Layout_Init((Layout *)iVar2);
    iVar1 = (int)LayoutRes_Load(s_interface_reizyu_leo_rei_10_dat, 0x447, (void *)1);
    if (((iVar1 != 0) && (iVar1 = (int)ResTable_Add(s_interface_reizyu_leo_rei_10_mot_mob, 0x446), iVar1 != 0)) &&
        (iVar1 = TexBank_Load(s_interface_reizyu_leo_rei_10_txb, 0x146, 0), iVar1 != 0)) {
        Layout_Setup((Layout *)iVar2, 0x447, 0x446, 0x146, 1, 1);
        Layout_PlayMotion((Layout *)iVar2, 0, 1, 0);
        Task_AddChild((Task *)g_RootTask, (Task *)param_1);
        Task_SetPriority((Task *)param_1, 7);
    }
    return param_1;
}
}
