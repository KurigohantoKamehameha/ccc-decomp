#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/reizyu.h"
#include "game/reizyu_leo_funcs.h"
#include "game/reizyu_leo_globals.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char s_interface_reizyu_leo_rei_10_dat[1], s_interface_reizyu_leo_rei_10_mot_mob[1],
    s_interface_reizyu_leo_rei_10_txb[1];
}

bool ReizyuLeo_Open(void)
{
    if (!g_ReizyuLeo) {
        struct ReizyuLeo *reizyuLeo = 0;
        struct ReizyuLeo *created = (struct ReizyuLeo *)Mem_New(0xB0);
        if (created) {
            ReizyuLeo_LoadAssets((int)created);
            reizyuLeo = created;
        }
        g_ReizyuLeo = reizyuLeo;
    }
    return g_ReizyuLeo != 0;
}

void ReizyuLeo_Close(ReizyuLeo *reizyuLeo)
{
    if (g_ReizyuLeo != 0) {
        g_ReizyuLeo->done = 1;
    }
    g_ReizyuLeo = 0;
}

int ReizyuLeo_IsDone(void)
{
    return (int)g_ReizyuLeo;
}

struct R {
    ReizyuLeo *p;

    R(ReizyuLeo *q) : p(q) {}
};

void ReizyuLeo_Update(ReizyuLeo *leo)
{
    R r(((ReizyuLeo *)&leo->layout));
    if (Layout_IsMotionStop((Layout *)r.p))
        ReizyuLeo_Close(r.p);
    else
        Layout_Update((Layout *)r.p);
}

void ReizyuLeo_Draw(ReizyuLeo *leo)
{
    Layout_Draw(&leo->layout);
}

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

void ReizyuLeo_Dtor(ReizyuLeo *leo, int f)
{
    if (leo) {
        leo->vtable = (void *)ReizyuLeo_vtable;
        Layout_Release(&leo->layout);
        TexBank_Free(0x146);
        ResTable_Remove(0x446);
        LayoutRes_Unload(0x447);
        Layout_Delete(&leo->layout, 2);
        Task_Dtor((Task *)leo, 0);
        if (f & 1)
            Mem_Free(leo);
    }
}
