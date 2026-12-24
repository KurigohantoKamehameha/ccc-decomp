#include "game/reizyu.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/reizyu_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" char Reizyu_vtable[1];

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
