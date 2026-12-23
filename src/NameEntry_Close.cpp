#include "game/save.h"
struct O { char p[0x34]; unsigned char b; };

extern "C" O *D_08A28C40;
extern "C" void NameEntry_Close(void){ if (D_08A28C40) { D_08A28C40->b = 1; D_08A28C40 = 0; } g_GameState.flags &= ~0x100000; }
