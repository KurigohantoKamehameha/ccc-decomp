#include "game/save.h"
#include "game/field_map.h"

extern "C" void FieldMap_RestoreBloom(FieldMap *map)
{
    g_GameState.screenParams[0] = map->bloom[0];
    g_GameState.screenParams[1] = map->bloom[1];
    g_GameState.screenParams[2] = map->bloom[2];
    g_GameState.screenParams[3] = map->bloom[3];
}
