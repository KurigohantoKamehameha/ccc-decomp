#include "game/funcs.h"
#include "game/layout.h"
#include "game/advice.h"
extern "C" char Advice_vtable[1];
extern "C" void AdviceState_Dtor(void *, int);

extern "C" void Advice_Dtor(struct Advice *advice, int f)
{
    if (advice) {
        advice->vtable = Advice_vtable;
        AdviceState_Dtor(((char *)&advice->state), 2);
        Layout_Delete((int)(&advice->layout), 2);
        Task_Dtor(advice, 0);
        if (f & 1)
            Mem_Free(advice);
    }
}
