#include "game/save.h"
#include "game/field_map.h"
struct S1;

struct S1 { char pad0[0x34]; int f34; int f38; int f3C; int f40; };
extern "C" void FieldMap_SaveBloom(FieldMap* p0){ p0->bloom[0] = g_GameState.ev[0]; p0->bloom[1] = g_GameState.ev[1]; p0->bloom[2] = g_GameState.ev[2]; p0->bloom[3] = g_GameState.ev[3]; }
