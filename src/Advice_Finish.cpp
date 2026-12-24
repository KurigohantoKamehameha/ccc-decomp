#include "game/advice.h"

extern "C" int Advice_SetParam(void*, void*);
extern "C" int Advice_Finish(Advice *p0){ unsigned char l0; l0 = 0x1; int r0 = Advice_SetParam(((char *)&p0->state), (&l0)); return r0; }
