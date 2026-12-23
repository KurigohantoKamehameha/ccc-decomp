#include "game/hunting_hud.h"

extern "C" HuntingHud* g_HuntingHud;
extern "C" void func_088C412C(void){ if (g_HuntingHud == 0) { return; } g_HuntingHud->flags = (g_HuntingHud->flags | 0x4); return; }
