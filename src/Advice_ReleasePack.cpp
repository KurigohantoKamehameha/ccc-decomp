#include "game/advice.h"
#include "game/advice_funcs.h"

extern "C" char Advice_Finish_method[];
extern "C" int Advice_SetState(void *, void *, int);

int Advice_ReleasePack(Advice *advice)
{
    int result = Advice_SetState(((char *)&advice->state), (&Advice_Finish_method), 0);
    return result;
}
