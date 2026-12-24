#include "game/layout.h"
#include "game/reizyu.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/reizyu_leo_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" char ReizyuLeo_vtable[1];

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
