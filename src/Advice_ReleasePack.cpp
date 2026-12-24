#include "game/advice.h"

extern "C" char Advice_Finish_method[];
extern "C" int Advice_SetState(void *, void*, int);
extern "C" int Advice_ReleasePack(Advice *p0){ int r0 = Advice_SetState(((char *)&p0->state), (&Advice_Finish_method), 0); return r0; }
