#include "game/funcs.h"
struct T { char b[0x108]; };
extern "C" struct T *g_SgPack;
extern "C" void SgPack_Ctor(struct T *);
extern "C" bool SgPack_Create(void){ if (!g_SgPack) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x108); if (p) { SgPack_Ctor(p); r = p; } g_SgPack = r; } return g_SgPack != 0; }
