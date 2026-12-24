#include "game/layout.h"
#include "game/sg.h"
#include "game/event_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/int_ring_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/sg_funcs.h"
#include "game/sg_list_funcs.h"
#include "game/sg_screen_funcs.h"
#include "game/sg_state_funcs.h"
#include "game/task_funcs.h"
extern "C" char Sg_vtable[1];
extern "C" void Layout_Dtor(void *, int);

void Sg_Dtor(Sg *sg, int f)
{
    if (sg) {
        sg->vtable = (void *)Sg_vtable;
        Event_ClearCurrentBusy();
        IntRing_Dtor(&sg->rings[3], 2);
        IntRing_Dtor(&sg->rings[2], 2);
        IntRing_Dtor(&sg->rings[1], 2);
        IntRing_Dtor((IntRing *)&sg->rings, 2);
        SgList_Dtor(((char *)&sg->list), 2);
        ScrollBar_Dtor(((char *)&sg->scrollBar), 2);
        FadeRect_Dtor(((char *)&sg->fade), 2);
        SgScreen_Dtor(((char *)&sg->asset), 2);
        Layout_Dtor(((char *)&sg->indicator), 2);
        SgState_Dtor(((char *)&sg->state), 2);
        Layout_Delete(&sg->profileBarLayout, 2);
        Layout_Delete(&sg->profileLayout, 2);
        Layout_Delete(&sg->layout110, 2);
        Layout_Delete(&sg->layoutB0, 2);
        Layout_Delete(&sg->layout, 2);
        Task_Dtor((Task *)sg, 0);
        if (f & 1)
            Mem_Free(sg);
    }
}
