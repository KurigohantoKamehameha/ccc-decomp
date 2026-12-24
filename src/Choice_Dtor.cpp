#include "game/choice.h"
#include "game/layout.h"
#include "game/choice_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char Choice_vtable[1];
extern "C" void Layout_Dtor(void *, int);

void Choice_Dtor(Choice *t, int f)
{
    if (t) {
        t->vtable = Choice_vtable;
        Layout_Dtor(t->surface, 2);
        Task_Dtor((Task *)t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
