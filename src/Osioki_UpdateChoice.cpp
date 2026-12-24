#include "game/osioki.h"

extern "C" int Osioki_UpdateOneChoice(Osioki *, int);
extern "C" int Osioki_UpdateTwoChoices(Osioki *, int);

extern "C" int Osioki_UpdateChoice(Osioki *osioki)
{
    if (!(osioki->modeStep != 0)) {
        int r1 = Osioki_UpdateTwoChoices(osioki, osioki->modeStep);
        return r1;
    }
    int r0 = Osioki_UpdateOneChoice(osioki, osioki->modeStep);
    return r0;
}
