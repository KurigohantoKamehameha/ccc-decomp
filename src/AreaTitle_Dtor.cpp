#include "game/layout.h"
#include "game/area_title.h"
#include "game/area_title_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/area_title_globals.h"

void AreaTitle_Dtor(AreaTitle *areaTitle, int f)
{
    if (areaTitle) {
        areaTitle->vtable = (void *)AreaTitle_vtable;
        Layout_Release((Layout *)((char *)areaTitle + 0x50));
        TexBank_Free(0x115);
        ResTable_Remove(0x15);
        LayoutRes_Unload(0x3C);
        Layout_Delete((Layout *)((char *)areaTitle + 0x50), 2);
        Task_Dtor((Task *)areaTitle, 0);
        if (f & 1)
            Mem_Free(areaTitle);
    }
}
