#include "game/title_advice.h"
#include "game/advice_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/title_advice_funcs.h"
#include "game/title_advice_globals.h"
extern "C" char TitleAdvice_vtable[1];

void TitleAdvice_Dtor(TitleAdvice *advice, int f)
{
    if (advice) {
        advice->vtable = TitleAdvice_vtable;
        Advice_Unload((Advice *)advice);
        g_TitleAdvice = 0;
        Task_Dtor((Task *)advice, 0);
        if (f & 1)
            Mem_Free(advice);
    }
}
