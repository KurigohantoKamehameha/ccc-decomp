#include "game/funcs.h"
#include "game/char_table.h"
extern "C" char D_08A2C888[1];
extern "C" void CharTable_Clear(void *);
extern "C" void CharTable_Dtor(struct CharTable *t, int f){ if (t) { t->f8 = (void *)D_08A2C888; CharTable_Clear(t); if (f & 1) Mem_Free(t); } }
