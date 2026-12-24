#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
extern "C" char s_pack_field_map_03d_pak[1];

void FieldMap_ReleasePak(FieldMap *map)
{
    char buf[256];
    sprintf(buf, s_pack_field_map_03d_pak, map->mapId);
    Pak_ReleaseByName((int)buf);
    Pak_Release((int)(buf));
}
