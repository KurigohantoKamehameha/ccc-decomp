#include "game/advice.h"

extern "C" int Advice_SetParam(void *, void *);

extern "C" int Advice_Finish(Advice *advice)
{
    unsigned char l0;
    l0 = 1;
    int result = Advice_SetParam(((char *)&advice->state), (&l0));
    return result;
}
