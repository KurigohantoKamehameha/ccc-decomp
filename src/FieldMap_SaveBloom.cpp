#include "game/save.h"
#include "game/field_map.h"
#include "game/field_map_funcs.h"

void FieldMap_SaveBloom(FieldMap *map)
{
    map->bloom[0] = g_GameState.screenParams[0];
    map->bloom[1] = g_GameState.screenParams[1];
    map->bloom[2] = g_GameState.screenParams[2];
    map->bloom[3] = g_GameState.screenParams[3];
}
