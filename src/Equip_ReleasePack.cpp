#include "game/equip_funcs.h"
#include "game/equip_globals.h"

extern "C" char s_pack_equip_pak[];
extern "C" int Pak_ReleaseByName(void *);
extern "C" int Pak_Release(void *);

int Equip_ReleasePack(void)
{
    Pak_ReleaseByName((&s_pack_equip_pak));
    int result = Pak_Release((&s_pack_equip_pak));
    g_EquipPackRequested = 0;
    return result;
}
