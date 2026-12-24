#include "game/funcs.h"
#include "game/advice.h"
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" void Advice_Unload(Advice* p0){ LayoutRes_Unload(0x46); TexBank_Free(0x10A); ResTable_Remove(0x1E); if ((*(int *)&p0->f48) == 0) { return; } Mob_Delete((*(int *)&p0->f48)); return; }
