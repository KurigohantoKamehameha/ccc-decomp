#include "game/layout.h"
#include "game/staff_roll.h"
extern "C" char StaffRoll_vtable[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void StaffRollState_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void StaffRoll_Dtor(struct StaffRoll *roll, int f)
{
    if (roll) {
        roll->vtable = (void *)StaffRoll_vtable;
        StaffRollState_Dtor(((char *)&roll->state), 2);
        Layout_Delete(((char *)&roll->layoutB0), 2);
        Layout_Delete(((char *)&roll->layout), 2);
        List_Release(roll, 0);
        if (f & 1) Mem_Free(roll);
    }
}
