#include "game/reizyu.h"
#include "game/layout.h"
#include "game/task_globals.h"
#include "game/reizyu_globals.h"

extern char s_interface_reizyu_rei_00_dat[1];
extern char s_interface_reizyu_rei_00_mob[1];
extern char s_interface_reizyu_rei_00_txb[1];
int Layout_Init();
int Layout_Setup();
int Layout_PlayMotion();
int LayoutRes_Load();
int ResTable_Add();
int TexBank_Load();
int Task_Ctor();
int Task_SetPriority();
int Task_AddChild();

unsigned int *Reizyu_LoadAssets(Reizyu *reizyu, int kind)
{
    void *pvVar1;
    int iVar2;
    Layout *p0;

    Task_Ctor(reizyu, 0);
    p0 = (void *)((char *)&reizyu->layout);
    reizyu->vtable = &Reizyu_vtable;
    Layout_Init(p0);
    pvVar1 = LayoutRes_Load(s_interface_reizyu_rei_00_dat, 0x417, (void *)0x1);
    if (((pvVar1 == (void *)0x0) ||
            (pvVar1 = ResTable_Add(s_interface_reizyu_rei_00_mob, 0x417), pvVar1 == (void *)0x0)) ||
        (iVar2 = TexBank_Load(s_interface_reizyu_rei_00_txb, 0x13c, 0), iVar2 == 0)) {
        return reizyu;
    }
    Layout_Setup(p0, 0x417, 0x417, 0x13c, '\x01', '\x01');
    if (kind < 0) {
        kind = 0;
    }
    Layout_PlayMotion(p0, kind, '\x01', '\0');
    Task_AddChild(g_RootTask, (int)reizyu);
    Task_SetPriority((int)reizyu, 7);
    return reizyu;
}
