#include "game/osioki.h"

extern "C" {
extern void Osioki_UpdateMode0(Osioki *);
extern void Osioki_UpdateMode1(Osioki *);
extern void Osioki_UpdateMode2(Osioki *);
extern void Osioki_UpdateMode3(Osioki *);
extern void Osioki_UpdateMode4(Osioki *);
extern void Osioki_UpdateChoice(Osioki *);
extern void Osioki_UpdateMode9(Osioki *);
extern void Osioki_UpdateMode10(Osioki *);
extern void Osioki_UpdateMode11(Osioki *);
extern void Osioki_UpdateMode12(Osioki *);

void Osioki_UpdateMain(Osioki *menu)
{
    switch (menu->mode) {
    case 0:
        Osioki_UpdateMode0(menu);
        return;
    case 1:
        Osioki_UpdateMode1(menu);
        return;
    case 2:
        Osioki_UpdateMode2(menu);
        return;
    case 3:
        Osioki_UpdateMode3(menu);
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
        Osioki_UpdateMode9(menu);
        return;
    case 10:
        Osioki_UpdateMode10(menu);
        return;
    case 11:
        Osioki_UpdateMode11(menu);
        return;
    case 12:
        Osioki_UpdateMode12(menu);
        break;
    }
}
}
