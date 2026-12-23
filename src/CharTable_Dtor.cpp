#include "game/funcs.h"
struct T { char p0[0x8]; void *f8; };
extern "C" char D_08A2C888[1];
extern "C" void CharTable_Clear(void *);
extern "C" void CharTable_Dtor(struct T *t, int f){ if (t) { t->f8 = (void *)D_08A2C888; CharTable_Clear(t); if (f & 1) Mem_Free(t); } }
