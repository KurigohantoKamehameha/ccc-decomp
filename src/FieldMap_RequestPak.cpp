#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern char s_pack_field_map_03d[1];

void FieldMap_RequestPak(FieldMap *state, int map)
{
    char path[256];
    sprintf(path, s_pack_field_map_03d, map);
    Pak_Request(path, 0, -1, 0, 0);
    state->mapId = map;
}
}
