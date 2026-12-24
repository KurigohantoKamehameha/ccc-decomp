#include "game/area_route.h"
#include "game/area_route_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_res_funcs.h"

extern "C" char D_089BBA54[];
extern "C" int Pak_Release(void *);

int AreaRoute_ReleasePack(AreaRoute *areaRoute)
{
    LayoutRes_Unload(0x4D);
    TexBank_Free(0xFF);
    ResTable_Remove(0x24);
    if (!(((int)areaRoute->mob) == 0)) {
        Mob_Delete((Mob *)areaRoute->mob);
    }
    int r4 = Pak_Release((&D_089BBA54));
    return r4;
}
