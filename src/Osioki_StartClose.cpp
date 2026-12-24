#include "game/osioki.h"

extern "C" char Osioki_UpdateClose_method[];
extern "C" int Osioki_GetModeDone();
extern "C" int Osioki_SetState(void *, void *, int);

extern "C" void Osioki_StartClose(Osioki *osioki)
{
    int result = Osioki_GetModeDone();
    if (result == 0) {
        return;
    }
    Osioki_SetState(((char *)&osioki->state), (&Osioki_UpdateClose_method), 0);
}
