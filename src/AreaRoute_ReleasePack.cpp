#include "game/area_route.h"

extern "C" char D_089BBA54[];
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" int Pak_Release(void *);

extern "C" int AreaRoute_ReleasePack(AreaRoute *areaRoute)
{
    LayoutRes_Unload(0x4D);
    TexBank_Free(0xFF);
    ResTable_Remove(0x24);
    if (!(((int)areaRoute->mob) == 0)) {
        Mob_Delete(((int)areaRoute->mob));
    }
    int r4 = Pak_Release((&D_089BBA54));
    return r4;
}
