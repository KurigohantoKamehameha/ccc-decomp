#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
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

bool Reizyu_Open(int kind)
{
    if (!g_Reizyu) {
        struct T *opened = 0;
        struct T *reizyu = (struct T *)Mem_New(0xB0);
        if (reizyu) {
            Reizyu_LoadAssets((Reizyu *)reizyu, kind);
            opened = reizyu;
        }
        g_Reizyu = (Reizyu *)opened;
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

Addr Reizyu_IsOpen(void)
{
    return (Addr)g_Reizyu;
}

struct R {
    REF(Reizyu) p;

    R(Reizyu *q) : p(q) {}
};

void Reizyu_Update(Reizyu *reizyu)
{
    R held(((Reizyu *)&reizyu->layout));
    if (Layout_IsMotionStop((Layout *)held.p))
        Reizyu_Close(held.p);
    else
        Layout_Update((Layout *)held.p);
}

void Reizyu_Draw(Reizyu *reizyu)
{
    Layout_Draw(&reizyu->layout);
}

extern char s_interface_reizyu_rei_00_dat[UNSIZED];
extern char s_interface_reizyu_rei_00_mob[UNSIZED];
extern char s_interface_reizyu_rei_00_txb[UNSIZED];

unsigned int *Reizyu_LoadAssets(Reizyu *reizyu, int kind)
{
    Task_Ctor((Task *)reizyu, 0);
    Layout *layout = &reizyu->layout;
    reizyu->vtable = &Reizyu_vtable;
    Layout_Init(layout);
    if (!LayoutRes_Load(s_interface_reizyu_rei_00_dat, 0x417, (int)1) ||
        !ResTable_Add(s_interface_reizyu_rei_00_mob, 0x417) || !TexBank_Load(s_interface_reizyu_rei_00_txb, 0x13c, 0))
        return (unsigned int *)reizyu;
    Layout_Setup(layout, 0x417, 0x417, 0x13c, 1, 1);
    if (kind < 0)
        kind = 0;
    Layout_PlayMotion(layout, kind, 1, 0);
    Task_AddChild(g_RootTask, (Task *)reizyu);
    Task_SetPriority((Task *)reizyu, 7);
    return (unsigned int *)reizyu;
}

void Reizyu_Dtor(Reizyu *reizyu, int flags)
{
    if (reizyu) {
        reizyu->vtable = Reizyu_vtable;
        Layout_Release(&reizyu->layout);
        TexBank_Free(0x13C);
        ResTable_Remove(0x417);
        LayoutRes_Unload(0x417);
        Layout_Delete((Layout *)(Addr)(&reizyu->layout), 2);
        Task_Dtor((Task *)reizyu, 0);
        if (flags & 1)
            Mem_Free(reizyu);
    }
}
