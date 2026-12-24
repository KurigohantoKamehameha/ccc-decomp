#include "game/advice.h"

extern "C" int Advice_SetParam(void *, void *);

extern "C" void Advice_Finish(Advice *advice)
{
    unsigned char l0;
    l0 = 1;
    Advice_SetParam(((char *)&advice->state), (&l0));
}
