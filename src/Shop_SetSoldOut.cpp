#include "game/funcs.h"
extern "C" int Shop_GetSoldOutFlag();
extern "C" void Shop_SetSoldOut(void){ int r0 = Shop_GetSoldOutFlag(); if (r0 < 0) { return; } Flag_Set(r0, 0x1); return; }
