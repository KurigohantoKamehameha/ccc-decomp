#include "game/funcs.h"

struct Equip {
    int w[0x2E];
};

struct Slot {
    Equip equip;
    int value;
};

extern "C" Equip *Equip_GetOwnedAt(int, int);
extern "C" int Equip_GetOwnedCount(void);

extern "C" int Equip_ListOwned(Slot *out, int max, int skip)
{
    if (!out || max <= 0)
        return 0;
    int n = 0;
    int count = Equip_CountOwned();
    for (int i = 0; i < count; i++) {
        Equip *e = Equip_GetOwnedAt(i, 0);
        if (!e)
            continue;
        if (--skip >= 0)
            continue;
        out[n].equip = *e;
        out[n].value = Equip_GetOwnedCount();
        if (++n >= max)
            break;
    }
    return n;
}
