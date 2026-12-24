#include "game/osioki.h"

extern "C" char Osioki_UpdateClose_method[];
extern "C" int Osioki_GetModeDone();
extern "C" int Osioki_SetState(void *, void*, int);
extern "C" void Osioki_StartClose(Osioki *p0){ int r0 = Osioki_GetModeDone(); if (r0 == 0) { return; } Osioki_SetState(((char *)&p0->state), (&Osioki_UpdateClose_method), 0); return; }
