#include "game/funcs.h"
#include "game/field_map.h"
extern "C" char s_pack_field_map_03d_pak[1];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void Pak_ReleaseByName(char *);

extern "C" void FieldMap_ReleasePak(struct FieldMap *map)
{
    char buf[256];
    sprintf(buf, s_pack_field_map_03d_pak, map->mapId);
    Pak_ReleaseByName(buf);
    Pak_Release((int)(buf));
}
