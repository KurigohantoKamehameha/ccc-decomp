#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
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
extern char s_interface_reizyu_leo_rei_10_dat[UNSIZED], s_interface_reizyu_leo_rei_10_mot_mob[UNSIZED],
    s_interface_reizyu_leo_rei_10_txb[UNSIZED];
}

bool ReizyuLeo_Open(void)
{
    if (!g_ReizyuLeo) {
        struct ReizyuLeo *reizyuLeo = 0;
        struct ReizyuLeo *created = (struct ReizyuLeo *)Mem_New(0xB0);
        if (created) {
            ReizyuLeo_LoadAssets((Addr)created);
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

Addr ReizyuLeo_IsOpen(void)
{
    return (Addr)g_ReizyuLeo;
}

struct R {
    REF(ReizyuLeo) p;

    R(ReizyuLeo *q) : p(q) {}
};

void ReizyuLeo_Update(ReizyuLeo *leo)
{
    R held(((ReizyuLeo *)&leo->layout));
    if (Layout_IsMotionStop((Layout *)held.p))
        ReizyuLeo_Close(held.p);
    else
        Layout_Update((Layout *)held.p);
}

void ReizyuLeo_Draw(ReizyuLeo *leo)
{
    Layout_Draw(&leo->layout);
}

Addr ReizyuLeo_LoadAssets(Addr reizyu)
{
    Addr loaded;
    Addr layout;

    Task_Ctor((Task *)reizyu, 0);
    layout = reizyu + 0x50;
    *(REF(unsigned char) *)(reizyu + 0x44) = (unsigned char *)&ReizyuLeo_vtable;
    Layout_Init((Layout *)layout);
    loaded = (Addr)LayoutRes_Load(s_interface_reizyu_leo_rei_10_dat, 0x447, (int)1);
    if (((loaded != 0) && (loaded = (Addr)ResTable_Add(s_interface_reizyu_leo_rei_10_mot_mob, 0x446), loaded != 0)) &&
        (loaded = TexBank_Load(s_interface_reizyu_leo_rei_10_txb, 0x146, 0), loaded != 0)) {
        Layout_Setup((Layout *)layout, 0x447, 0x446, 0x146, 1, 1);
        Layout_PlayMotion((Layout *)layout, 0, 1, 0);
        Task_AddChild(g_RootTask, (Task *)reizyu);
        Task_SetPriority((Task *)reizyu, 7);
    }
    return reizyu;
}

void ReizyuLeo_Dtor(ReizyuLeo *leo, int flags)
{
    if (leo) {
        leo->vtable = ReizyuLeo_vtable;
        Layout_Release(&leo->layout);
        TexBank_Free(0x146);
        ResTable_Remove(0x446);
        LayoutRes_Unload(0x447);
        Layout_Delete(&leo->layout, 2);
        Task_Dtor((Task *)leo, 0);
        if (flags & 1)
            Mem_Free(leo);
    }
}
