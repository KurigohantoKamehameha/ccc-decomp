#include "game/hunting_funcs.h"
#include "game/pak_funcs.h"
#include "game/hunting_get_globals.h"

void Hunting_RequestPack(int p0)
{
    if (!((p0 < 2) == 0)) {
        if (!(p0 < 0)) {
            Pak_Request((const char *)(&D_089BC030), 0, -1, 0, 0);
            return;
        }
        return;
    }
    if (!((p0 < 4) == 0)) {
        Pak_Request((const char *)(&D_089BC044), 0, -1, 0, 0);
        return;
    }
    return;
}
