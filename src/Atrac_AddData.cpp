#include "game/atrac.h"

extern "C" int File_GetReadSize(int);
extern "C" int sceAtracAddStreamData(int, unsigned int);
extern "C" void Atrac_AddData(Atrac* o){ int n = File_GetReadSize(o->f34); if (n < 0) return; if (sceAtracAddStreamData(o->f14, n) < 0) return; o->f24 = 0; }
