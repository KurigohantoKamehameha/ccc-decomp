#include "game/save.h"
#include "game/field_map.h"

struct S2 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" void FieldMap_RestoreBloom(FieldMap *map)
{
    g_GameState.ev[0] = map->bloom[0];
    g_GameState.ev[1] = map->bloom[1];
    g_GameState.ev[2] = map->bloom[2];
    g_GameState.ev[3] = map->bloom[3];
}
