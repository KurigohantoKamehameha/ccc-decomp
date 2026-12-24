#include "game/screen_state.h"
#include "game/layout.h"
#include "game/sg.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/int_ring_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/sg_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/sg_globals.h"

struct Res {
    int general, generalSize, records, recordsSize, extra, extraSize;
    int ids[5];
    int slots[5];
};

extern "C" {
extern const ScreenStateFunc Sg_ReleasePack_method;

void Sg_Unload(Sg *sg)
{
    ScrollBar_Release(((char *)&sg->scrollBar));
    IntRing_Clear(((char *)&sg->rings[3]));
    IntRing_Clear(((char *)&sg->rings[2]));
    IntRing_Clear(((char *)&sg->rings));
    IntRing_Clear(((char *)&sg->rings[1]));
    Layout_Release(&sg->layout110);
    Layout_Release(&sg->layoutB0);
    Layout_Release(&sg->layout);
    File_Free((void *)((Res *)&g_SgFiles)->records);
    FileRef_Free((FileRef *)((Res *)&g_SgFiles));
    ((Res *)&g_SgFiles)->general = 0;
    ((Res *)&g_SgFiles)->generalSize = 0;
    ((Res *)&g_SgFiles)->records = 0;
    ((Res *)&g_SgFiles)->recordsSize = 0;
    ((Res *)&g_SgFiles)->extra = 0;
    ((Res *)&g_SgFiles)->extraSize = 0;
    for (unsigned int i = 0; i < 5; i++)
        ((Res *)&g_SgFiles)->ids[i] = 0;
    for (unsigned int i = 0; i < 5; i++)
        ((Res *)&g_SgFiles)->slots[i] = 0;
    TexBank_Free(0x258);
    ResTable_Remove(0x42D);
    ResTable_Remove(0x42B);
    ResTable_Remove(0x42A);
    ResTable_Remove(0x429);
    LayoutRes_Unload(0x42D);
    LayoutRes_Unload(0x42B);
    LayoutRes_Unload(0x42A);
    LayoutRes_Unload(0x429);
    Sg_SetState(&sg->state, Sg_ReleasePack_method, 0);
}
}
