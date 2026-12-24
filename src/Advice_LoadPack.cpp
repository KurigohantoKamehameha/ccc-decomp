#include "game/advice.h"

extern "C" char Bbc_LoadAssets_method[];
extern "C" int Advice_SetState(void *, void*, int);
extern "C" int Advice_LoadPack(Advice *p0){ int r0 = Advice_SetState(((char *)&p0->state), (&Bbc_LoadAssets_method), 0); return r0; }
