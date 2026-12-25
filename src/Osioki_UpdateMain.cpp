#include "game/osioki.h"
#include "game/osioki_funcs.h"

extern "C" {

void Osioki_UpdateMain(Osioki *menu)
{
    switch (menu->mode) {
    case 0:
        Osioki_UpdateMode0((OsiokiScreen *)menu);
        return;
    case 1:
        Osioki_UpdateMode1((OsiokiScreen *)menu);
        return;
    case 2:
        Osioki_UpdateMode2((OsiokiScreen *)menu);
        return;
    case 3:
        Osioki_UpdateMode3((OsiokiScreen *)menu);
        return;
    case 4:
        Osioki_UpdateMode4(menu);
        return;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        Osioki_UpdateChoice(menu);
        return;
    case 9:
        Osioki_UpdateMode9((OsiokiScreen *)menu);
        return;
    case 10:
        Osioki_UpdateMode10((OsiokiScreen *)menu);
        return;
    case 11:
        Osioki_UpdateMode11(menu);
        return;
    case 12:
        Osioki_UpdateMode12((OsiokiScreen *)menu);
        break;
    }
}
}
