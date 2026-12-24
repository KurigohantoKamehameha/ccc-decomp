#include "game/advice.h"
#include "game/advice_funcs.h"

extern "C" char Bbc_LoadAssets_method[];
extern "C" int Advice_SetState(void *, void *, int);

int Advice_LoadPack(Advice *advice)
{
    int result = Advice_SetState(((char *)&advice->state), (&Bbc_LoadAssets_method), 0);
    return result;
}
