#include "game/equip_funcs.h"
#include "game/pak_funcs.h"

extern "C" int g_EquipPackRequested;
extern "C" char s_pack_equip[];

void Equip_RequestPack(void)
{
    if (g_EquipPackRequested != 0) {
        return;
    }
    g_EquipPackRequested = (g_EquipPackRequested + 1);
    Pak_Request((char *)((&s_pack_equip)), 0, -1, 0, 0);
}
