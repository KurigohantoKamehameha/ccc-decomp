#include "game/osioki.h"
#include "game/osioki_funcs.h"

extern "C" char Osioki_UpdateClose_method[];
extern "C" int Osioki_SetState(void *, void *, int);

void Osioki_StartClose(Osioki *osioki)
{
    int result = Osioki_GetModeDone(osioki);
    if (result == 0) {
        return;
    }
    Osioki_SetState(((char *)&osioki->state), (&Osioki_UpdateClose_method), 0);
}
