#include "game/save.h"
#include "game/field_map.h"

struct S1 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" void FieldMap_SaveBloom(FieldMap *map)
{
    map->bloom[0] = g_GameState.screenParams[0];
    map->bloom[1] = g_GameState.screenParams[1];
    map->bloom[2] = g_GameState.screenParams[2];
    map->bloom[3] = g_GameState.screenParams[3];
}
