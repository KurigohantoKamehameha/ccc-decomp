#include "game/reizyu.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/reizyu_funcs.h"
#include "game/reizyu_globals.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

struct T;

bool Reizyu_Open(int a)
{
    if (!g_Reizyu) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0xB0);
        if (p) {
            Reizyu_LoadAssets((Reizyu *)p, a);
            r = p;
        }
        g_Reizyu = (Reizyu *)r;
    }
    return g_Reizyu != 0;
}

void Reizyu_Close(Reizyu *reizyu)
{
    if (g_Reizyu != 0) {
        g_Reizyu->done = 1;
    }
    g_Reizyu = 0;
}

int Reizyu_IsDone(void)
{
    return (int)g_Reizyu;
}

struct R {
    Reizyu *p;

    R(Reizyu *q) : p(q) {}
};

void Reizyu_Update(Reizyu *reizyu)
{
    R r(((Reizyu *)&reizyu->layout));
    if (Layout_IsMotionStop((Layout *)r.p))
        Reizyu_Close(r.p);
    else
        Layout_Update((Layout *)r.p);
}

void Reizyu_Draw(Reizyu *reizyu)
{
    Layout_Draw(&reizyu->layout);
}

extern char s_interface_reizyu_rei_00_dat[1];
extern char s_interface_reizyu_rei_00_mob[1];
extern char s_interface_reizyu_rei_00_txb[1];

unsigned int *Reizyu_LoadAssets(Reizyu *reizyu, int kind)
{
    void *pvVar1;
    int iVar2;
    Layout *p0;

    Task_Ctor((Task *)reizyu, 0);
    p0 = (Layout *)(void *)((char *)&reizyu->layout);
    reizyu->vtable = &Reizyu_vtable;
    Layout_Init(p0);
    pvVar1 = LayoutRes_Load(s_interface_reizyu_rei_00_dat, 0x417, (void *)0x1);
    if (((pvVar1 == (void *)0x0) ||
            (pvVar1 = ResTable_Add(s_interface_reizyu_rei_00_mob, 0x417), pvVar1 == (void *)0x0)) ||
        (iVar2 = TexBank_Load(s_interface_reizyu_rei_00_txb, 0x13c, 0), iVar2 == 0)) {
        return (unsigned int *)reizyu;
    }
    Layout_Setup(p0, 0x417, 0x417, 0x13c, '\x01', '\x01');
    if (kind < 0) {
        kind = 0;
    }
    Layout_PlayMotion(p0, kind, '\x01', '\0');
    Task_AddChild(g_RootTask, (Task *)reizyu);
    Task_SetPriority((Task *)reizyu, 7);
    return (unsigned int *)reizyu;
}

void Reizyu_Dtor(Reizyu *reizyu, int f)
{
    if (reizyu) {
        reizyu->vtable = Reizyu_vtable;
        Layout_Release(&reizyu->layout);
        TexBank_Free(0x13C);
        ResTable_Remove(0x417);
        LayoutRes_Unload(0x417);
        Layout_Delete((Layout *)(int)(((char *)&reizyu->layout)), 2);
        Task_Dtor((Task *)reizyu, 0);
        if (f & 1)
            Mem_Free(reizyu);
    }
}
