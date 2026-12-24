#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern char s_interface_reizyu_leo_rei_10_dat[1];
extern char s_interface_reizyu_leo_rei_10_mot_mob[1];
extern char s_interface_reizyu_leo_rei_10_txb[1];
extern int g_RootTask;
extern int ReizyuLeo_vtable;
int Layout_Setup(...);
int Task_SetPriority(...);

int ReizyuLeo_LoadAssets(int param_1)
{
    int iVar1;
    int iVar2;

    Task_Ctor((void *)param_1, 0);
    iVar2 = param_1 + 0x50;
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&ReizyuLeo_vtable;
    Layout_Init((void *)iVar2);
    iVar1 = (int)LayoutRes_Load(s_interface_reizyu_leo_rei_10_dat, 0x447, (void *)1);
    if (((iVar1 != 0) && (iVar1 = (int)ResTable_Add(s_interface_reizyu_leo_rei_10_mot_mob, 0x446), iVar1 != 0)) &&
        (iVar1 = TexBank_Load(s_interface_reizyu_leo_rei_10_txb, 0x146, 0), iVar1 != 0)) {
        Layout_Setup(iVar2, 0x447, 0x446, 0x146, 1, 1);
        Layout_PlayMotion((void *)iVar2, 0, 1, 0);
        Task_AddChild(g_RootTask, param_1);
        Task_SetPriority(param_1, 7);
    }
    return param_1;
}
}
