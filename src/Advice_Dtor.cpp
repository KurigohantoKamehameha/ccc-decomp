#include "game/layout.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/advice_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char Advice_vtable[1];

void Advice_Dtor(Advice *advice, int f)
{
    if (advice) {
        advice->vtable = Advice_vtable;
        AdviceState_Dtor(((char *)&advice->state), 2);
        Layout_Delete(&advice->layout, 2);
        Task_Dtor((Task *)advice, 0);
        if (f & 1)
            Mem_Free(advice);
    }
}
