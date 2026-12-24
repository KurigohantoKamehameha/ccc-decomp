#include "game/funcs.h"
#include "game/title_advice.h"
extern "C" char TitleAdvice_vtable[1];
extern "C" void *g_TitleAdvice;
extern "C" void Advice_Unload(struct TitleAdvice *);

extern "C" void TitleAdvice_Dtor(struct TitleAdvice *advice, int f)
{
    if (advice) {
        advice->vtable = TitleAdvice_vtable;
        Advice_Unload(advice);
        g_TitleAdvice = 0;
        Task_Dtor(advice, 0);
        if (f & 1)
            Mem_Free(advice);
    }
}
