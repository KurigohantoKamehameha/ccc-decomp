#include "game/osioki.h"
#include "game/osioki_funcs.h"

void Osioki_UpdateChoice(Osioki *osioki)
{
    if (osioki->modeStep == 0) {
        Osioki_UpdateTwoChoices((SelectionScreen *)osioki);
        return;
    }
    Osioki_UpdateOneChoice((Screen *)osioki);
}
