#include "game/save.h"
struct O { char p[0x34]; unsigned char b; };

extern "C" O *g_NameEntry;
extern "C" void NameEntry_Close(void){ if (g_NameEntry) { g_NameEntry->b = 1; g_NameEntry = 0; } g_GameState.flags &= ~0x100000; }
