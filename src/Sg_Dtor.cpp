#include "game/layout.h"
#include "game/sg.h"
extern "C" char Sg_vtable[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void SgScreen_Dtor(void *, int);
extern "C" void SgList_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void FadeRect_Dtor(void *, int);
extern "C" void Event_ClearCurrentBusy(void *);
extern "C" void Task_Dtor(void *, int);
extern "C" void SgState_Dtor(void *, int);
extern "C" void IntRing_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void Sg_Dtor(struct Sg *sg, int f)
{
    if (sg) {
        sg->vtable = (void *)Sg_vtable;
        Event_ClearCurrentBusy(Sg_vtable);
        IntRing_Dtor(((char *)&sg->rings[3]), 2);
        IntRing_Dtor(((char *)&sg->rings[2]), 2);
        IntRing_Dtor(((char *)&sg->rings[1]), 2);
        IntRing_Dtor(((char *)&sg->rings), 2);
        SgList_Dtor(((char *)&sg->list), 2);
        ScrollBar_Dtor(((char *)&sg->scrollBar), 2);
        FadeRect_Dtor(((char *)&sg->fade), 2);
        SgScreen_Dtor(((char *)&sg->asset), 2);
        Layout_Dtor(((char *)&sg->indicator), 2);
        SgState_Dtor(((char *)&sg->state), 2);
        Layout_Delete(((char *)&sg->profileBarLayout), 2);
        Layout_Delete(((char *)&sg->profileLayout), 2);
        Layout_Delete(((char *)&sg->layout110), 2);
        Layout_Delete(((char *)&sg->layoutB0), 2);
        Layout_Delete(((char *)&sg->layout), 2);
        Task_Dtor(sg, 0);
        if (f & 1)
            Mem_Free(sg);
    }
}
