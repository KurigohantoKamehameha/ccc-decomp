#include "game/array_funcs.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/sg.h"
#include "game/event_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/int_ring_funcs.h"
#include "game/layout_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/sg_asset_funcs.h"
#include "game/sg_funcs.h"
#include "game/sg_item_funcs.h"
#include "game/sg_lines_funcs.h"
#include "game/sg_list_funcs.h"
#include "game/sg_text_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/sg_globals.h"

extern const ScreenStateFunc Sg_LoadPack_method;
int SgState_Ctor();

int Sg_Ctor(Sg *sg, unsigned int param_2, unsigned int param_3)
{
    Task_Ctor(sg, 0);
    sg->vtable = &Sg_vtable;
    Layout_Init((Layout *)((char *)&sg->layout));
    Layout_Init((Layout *)((char *)&sg->layoutB0));
    Layout_Init((Layout *)((char *)&sg->layout110));
    Layout_Init((Layout *)((char *)&sg->profileLayout));
    Layout_Init((Layout *)((char *)&sg->profileBarLayout));
    SgState_Ctor((char *)&sg->state);
    Layout_Ctor((Layout *)((char *)&sg->indicator));
    SgAsset_Init((char *)&sg->asset);
    FadeRect_Ctor((char *)&sg->fade, 0xb4000000, 3, 1, 0);
    ScrollBar_Ctor((char *)&sg->scrollBar);
    __vec_new((char *)sg->items, 0xc, 0x60, SgItem_Ctor);
    SgLines_Ctor((char *)sg->lines);
    __vec_new((char *)sg->texts, 5, 0x800, SgText_Ctor);
    SgList_Ctor((char *)sg->list);
    IntRing_Ctor((char *)sg->rings);
    IntRing_Ctor((char *)&sg->rings[1]);
    g_RootTask = g_RootTask;
    IntRing_Ctor((char *)&sg->rings[2]);
    IntRing_Ctor((char *)&sg->rings[3]);
    sg->mode = 0;
    sg->openMode = param_2;
    sg->openChara = param_3;
    sg->savedVoice = 0xffffffff;
    sg->profileReady = 1;
    Event_SetCurrentBusy();
    Task_AddChild(g_RootTask, sg);
    Task_SetPriority(sg, 7);
    Sg_SetState((char *)&sg->state, Sg_LoadPack_method, 0);
    LoadScreen_SetMode(0);
    return sg;
}
