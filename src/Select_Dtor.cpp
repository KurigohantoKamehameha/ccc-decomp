#include "game/select.h"
#include "game/layout.h"
#include "game/mem_funcs.h"
#include "game/select_funcs.h"
#include "game/task_funcs.h"
extern "C" char Select_vtable[1];
extern "C" void Layout_Dtor(void *, int);

void Select_Dtor(Select *t, int f)
{
    if (t) {
        t->vtable = Select_vtable;
        Layout_Dtor(t->indicator, 2);
        Task_Dtor((Task *)t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
