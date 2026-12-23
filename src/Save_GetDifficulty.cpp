#include "game/save.h"
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" int Save_GetDifficulty(void){  return g_Save.config.difficulty; }
