#include "game/funcs.h"
struct T { char b[0x20C]; };
extern "C" struct T *g_CharaAssets;
extern "C" void CharaAssets_Ctor(struct T *);
extern "C" bool CharaAssets_Create(void){ if (!g_CharaAssets) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x20C); if (p) { CharaAssets_Ctor(p); r = p; } g_CharaAssets = r; } return g_CharaAssets != 0; }
