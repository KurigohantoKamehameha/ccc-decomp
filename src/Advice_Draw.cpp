#include "game/layout.h"
#include "game/advice.h"

extern "C" char Advice_UpdateMotion_method[];
extern "C" int Advice_IsState(void *, void *);
extern "C" int Layout_Draw(Layout *);

extern "C" void Advice_Draw(Advice *advice)
{
    int result = Advice_IsState(((char *)&advice->state), (&Advice_UpdateMotion_method));
    if (result == 0) {
        return;
    }
    Layout_Draw((Layout *)((char *)&advice->layout));
}
